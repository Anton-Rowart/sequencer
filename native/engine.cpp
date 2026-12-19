#include <napi.h>
#include <ableton/Link.hpp>
#include <RtMidi.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
#include <map>
#include <mutex>
#include <thread>
#include <vector>
#include <string>
#include <cstdlib>
#include <stdexcept>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

static std::unique_ptr<ableton::Link> linkInstance;

static ableton::Link& getLink() {
    if (!linkInstance) {
        linkInstance = std::make_unique<ableton::Link>(120.0);
    }

    return *linkInstance;
}

static std::atomic<bool> active{false};
static std::atomic<long long> currentStep{-1};

static std::thread playbackThread;
static std::mutex engineMutex;

struct Track {
    unsigned char note;
    std::vector<unsigned char> steps;
    int id = 0;
};
struct PendingPattern {
    int slot;
    std::vector<unsigned char> steps;
};
static std::map<int, PendingPattern> pendingPatterns;
static std::map<int, PendingPattern> appliedPatterns;

static int stepsPerBar = 16;
static constexpr int maxTrackLength = 64;
static std::vector<Track> tracks;
static std::array<bool, 128> soundingNotes{};

static std::unique_ptr<RtMidiOut> midiOut;

#ifdef _WIN32

using CreatePortFn = void* (WINAPI*)(
    const wchar_t*, void*, uintptr_t, DWORD, DWORD
);

using SendDataFn = BOOL (WINAPI*)(
    void*, unsigned char*, DWORD
);

using ClosePortFn = void (WINAPI*)(void*);

static HMODULE virtualMidiDll = nullptr;
static void* virtualPort = nullptr;

static CreatePortFn createPortFn = nullptr;
static SendDataFn sendDataFn = nullptr;
static ClosePortFn closePortFn = nullptr;

#endif

// MIDI output

static void sendMidi(
    unsigned char status,
    unsigned char note,
    unsigned char velocity
) {
    std::vector<unsigned char> message = {
        status, note, velocity
    };

#ifdef _WIN32
    if (virtualPort && sendDataFn) {
        sendDataFn(
            virtualPort,
            message.data(),
            static_cast<DWORD>(message.size())
        );

        return;
    }
#endif

    // RtMidi reports isPortOpen() only for connections to existing ports.
    if (midiOut) {
        midiOut->sendMessage(&message);
    }
}

static void silence() {
    for (size_t note = 0; note < soundingNotes.size(); ++note) {
        if (soundingNotes[note]) {
            sendMidi(0x89, static_cast<unsigned char>(note), 0);
            soundingNotes[note] = false;
        }
    }
}

static void closeMidi() {
    silence();

    if (midiOut) {
        midiOut->closePort();
        midiOut.reset();
    }

#ifdef _WIN32
    if (virtualPort && closePortFn) {
        closePortFn(virtualPort);
        virtualPort = nullptr;
    }

    if (virtualMidiDll) {
        FreeLibrary(virtualMidiDll);
        virtualMidiDll = nullptr;
    }

    createPortFn = nullptr;
    sendDataFn = nullptr;
    closePortFn = nullptr;
#endif
}

// Native playback thread

static void playbackLoop() {
    auto& abletonLink = *linkInstance;

    long long lastAbsoluteStep = 0;
    long long firstBarStep = 0;
    bool initialized = false;

    while (active.load()) {
        try {
            auto state = abletonLink.captureAppSessionState();
            auto now = abletonLink.clock().micros();
            auto startTime = state.timeForIsPlaying();

            {
                std::lock_guard<std::mutex> lock(engineMutex);

                if (state.isPlaying() && now >= startTime) {
                    constexpr double beatsPerBar = 4.0;
                    const double stepsPerBeat = stepsPerBar / beatsPerBar;
                    const auto beat = state.beatAtTime(now, beatsPerBar);
                    const auto absoluteStep = static_cast<long long>(std::floor(beat * stepsPerBeat));

                    if (!initialized) {
                        const auto startBeat = state.beatAtTime(startTime, beatsPerBar);
                        firstBarStep = static_cast<long long>(
                            std::floor(startBeat / beatsPerBar + 1e-6)
                        ) * stepsPerBar;
                    }

                    if (!initialized || absoluteStep != lastAbsoluteStep) {
                        const auto step = std::max(0LL, absoluteStep - firstBarStep);

                        if (step % stepsPerBar == 0) {
                            for (auto& track : tracks) {
                                auto pending = pendingPatterns.find(track.id);
                                if (pending == pendingPatterns.end()) continue;
                                track.steps = pending->second.steps;
                                appliedPatterns[track.id] = pending->second;
                            }
                            pendingPatterns.clear();
                        }

                        silence();
                        std::array<unsigned char, 128> velocities{};
                        for (const auto& track : tracks) {
                            const auto velocity = track.steps[step % track.steps.size()];
                            auto& noteVelocity = velocities[track.note];
                            noteVelocity = std::max(velocity, noteVelocity);
                        }

                        for (size_t note = 0; note < velocities.size(); ++note) {
                            if (velocities[note] == 0) continue;
                            soundingNotes[note] = true;
                            sendMidi(0x99, static_cast<unsigned char>(note), velocities[note]);
                        }

                        lastAbsoluteStep = absoluteStep;
                        currentStep.store(step);
                        initialized = true;
                    }
                } else if (initialized || currentStep.load() >= 0) {
                    silence();
                    currentStep.store(-1);
                    initialized = false;
                }
            }
        } catch (...) {
            currentStep.store(-1);
            initialized = false;
        }

        std::this_thread::sleep_for(std::chrono::microseconds(250));
    }

    std::lock_guard<std::mutex> lock(engineMutex);

    try {
        silence();
    } catch (...) {}

    currentStep.store(-1);
}

static void shutdownEngine() {
    active.store(false);

    if (playbackThread.joinable()) {
        playbackThread.join();
    }

    {
        std::lock_guard<std::mutex> lock(engineMutex);

        try {
            closeMidi();
        } catch (...) {}
    }

    if (linkInstance) {
        linkInstance->enableStartStopSync(false);
        linkInstance->enable(false);
        linkInstance.reset();
    }

    currentStep.store(-1);
}

// Link API

Napi::String Hello(const Napi::CallbackInfo& info) {
    return Napi::String::New(
        info.Env(),
        "Native sequencer engine connected"
    );
}

Napi::Value EnableLink(const Napi::CallbackInfo& info) {
    bool enabled = info[0].As<Napi::Boolean>().Value();

    try {
        auto& abletonLink = getLink();

        abletonLink.enable(enabled);
        abletonLink.enableStartStopSync(enabled);

    } catch (const std::exception& e) {
        Napi::Error::New(info.Env(), e.what())
            .ThrowAsJavaScriptException();
    } catch (...) {
        Napi::Error::New(info.Env(), "Link initialization failed")
            .ThrowAsJavaScriptException();
    }

    return info.Env().Undefined();
}

Napi::Value SetBpm(const Napi::CallbackInfo& info) {
    double bpm = info[0].As<Napi::Number>().DoubleValue();

    if (!std::isfinite(bpm) || bpm < 30 || bpm > 300) {
        Napi::RangeError::New(info.Env(), "Invalid BPM")
            .ThrowAsJavaScriptException();

        return info.Env().Undefined();
    }

    auto& abletonLink = getLink();

    auto state = abletonLink.captureAppSessionState();

    state.setTempo(
        bpm,
        abletonLink.clock().micros()
    );

    abletonLink.commitAppSessionState(state);

    return info.Env().Undefined();
}

Napi::Number GetBpm(const Napi::CallbackInfo& info) {
    auto& abletonLink = getLink();

    auto state = abletonLink.captureAppSessionState();

    return Napi::Number::New(
        info.Env(),
        state.tempo()
    );
}

Napi::Number GetPeers(const Napi::CallbackInfo& info) {
    auto& abletonLink = getLink();

    return Napi::Number::New(
        info.Env(),
        abletonLink.numPeers()
    );
}

Napi::Value SetPlaying(const Napi::CallbackInfo& info) {
    bool playing = info[0].As<Napi::Boolean>().Value();

    auto& abletonLink = getLink();

    auto state = abletonLink.captureAppSessionState();
    auto now = abletonLink.clock().micros();

    state.setIsPlaying(playing, now);

    if (playing) {
        state.requestBeatAtStartPlayingTime(0.0, 4.0);
    }

    abletonLink.commitAppSessionState(state);

    return info.Env().Undefined();
}

Napi::Boolean IsPlaying(const Napi::CallbackInfo& info) {
    auto& abletonLink = getLink();

    auto state = abletonLink.captureAppSessionState();

    return Napi::Boolean::New(
        info.Env(),
        state.isPlaying()
    );
}

Napi::Number GetBeat(const Napi::CallbackInfo& info) {
    auto& abletonLink = getLink();

    auto state = abletonLink.captureAppSessionState();

    return Napi::Number::New(
        info.Env(),
        state.beatAtTime(
            abletonLink.clock().micros(),
            4.0
        )
    );
}

Napi::Number GetPhase(const Napi::CallbackInfo& info) {
    auto& abletonLink = getLink();

    auto state = abletonLink.captureAppSessionState();

    return Napi::Number::New(
        info.Env(),
        state.phaseAtTime(
            abletonLink.clock().micros(),
            4.0
        )
    );
}

// Playback API

Napi::Value StartEngine(const Napi::CallbackInfo& info) {
    try {
        getLink();

        if (!active.exchange(true)) {
            try {
                playbackThread = std::thread(playbackLoop);
            } catch (...) {
                active.store(false);
                throw;
            }
        }

    } catch (const std::exception& e) {
        Napi::Error::New(info.Env(), e.what())
            .ThrowAsJavaScriptException();

    } catch (...) {
        Napi::Error::New(info.Env(), "Engine startup failed")
            .ThrowAsJavaScriptException();
    }

    return info.Env().Undefined();
}

Napi::Value Shutdown(const Napi::CallbackInfo& info) {
    shutdownEngine();

    return info.Env().Undefined();
}

Napi::Number GetCurrentStep(const Napi::CallbackInfo& info) {
    return Napi::Number::New(
        info.Env(),
        static_cast<double>(currentStep.load())
    );
}

Napi::Value SetPattern(const Napi::CallbackInfo& info) {
    const auto invalidPattern = [&info]() {
        Napi::TypeError::New(info.Env(), "Invalid pattern").ThrowAsJavaScriptException();
        return info.Env().Undefined();
    };

    if (!info[0].IsNumber() || !info[1].IsArray()) {
        return invalidPattern();
    }
    const double resolution = info[0].As<Napi::Number>().DoubleValue();
    auto input = info[1].As<Napi::Array>();
    if (resolution != 8 && resolution != 16) {
        return invalidPattern();
    }

    std::vector<Track> nextTracks;
    nextTracks.reserve(input.Length());
    for (uint32_t t = 0; t < input.Length(); ++t) {
        const auto entry = input.Get(t);
        if (!entry.IsObject()) return invalidPattern();

        auto track = entry.As<Napi::Object>();
        const auto noteValue = track.Get("note");
        const auto stepValue = track.Get("steps");
        if (!noteValue.IsNumber() || !stepValue.IsArray()) return invalidPattern();

        const double note = noteValue.As<Napi::Number>().DoubleValue();
        auto row = stepValue.As<Napi::Array>();
        const auto length = row.Length();
        if (!(note >= 0 && note <= 127 && std::floor(note) == note) ||
            ((length < 1 || length > 16) && length != 32 && length != maxTrackLength)) {
            return invalidPattern();
        }

        Track nextTrack{static_cast<unsigned char>(note), {}};
        auto idValue = track.Get("id");
        if (idValue.IsNumber()) nextTrack.id = idValue.As<Napi::Number>().Int32Value();
        nextTrack.steps.reserve(length);
        for (uint32_t step = 0; step < length; ++step) {
            const auto value = row.Get(step);
            if (value.IsBoolean()) {
                nextTrack.steps.push_back(value.As<Napi::Boolean>().Value() ? 127 : 0);
                continue;
            }
            if (!value.IsNumber()) return invalidPattern();
            const double velocity = value.As<Napi::Number>().DoubleValue();
            if (!(velocity >= 0 && velocity <= 127 && std::floor(velocity) == velocity)) {
                return invalidPattern();
            }
            nextTrack.steps.push_back(static_cast<unsigned char>(velocity));
        }
        nextTracks.push_back(std::move(nextTrack));
    }

    {
        std::lock_guard<std::mutex> lock(engineMutex);
        stepsPerBar = static_cast<int>(resolution);
        for (auto& track : nextTracks) {
            auto applied = appliedPatterns.find(track.id);
            if (track.id != 0 && applied != appliedPatterns.end()) {
                track.steps = applied->second.steps;
            }
        }
        for (auto it = pendingPatterns.begin(); it != pendingPatterns.end();) {
            const bool exists = std::any_of(nextTracks.begin(), nextTracks.end(),
                [id = it->first](const Track& track) { return track.id == id; });
            if (!exists) it = pendingPatterns.erase(it);
            else ++it;
        }
        tracks = std::move(nextTracks);
    }

    return info.Env().Undefined();
}

Napi::Value QueuePattern(const Napi::CallbackInfo& info) {
    if (info.Length() < 3 || !info[0].IsNumber() || !info[1].IsNumber() || !info[2].IsArray()) {
        Napi::TypeError::New(info.Env(), "Invalid queued pattern").ThrowAsJavaScriptException();
        return info.Env().Undefined();
    }
    const int id = info[0].As<Napi::Number>().Int32Value();
    const int slot = info[1].As<Napi::Number>().Int32Value();
    auto row = info[2].As<Napi::Array>();
    if (id <= 0 || slot < 0 || slot >= 8 || row.Length() == 0 || row.Length() > 64) {
        Napi::TypeError::New(info.Env(), "Invalid queued pattern").ThrowAsJavaScriptException();
        return info.Env().Undefined();
    }
    std::vector<unsigned char> steps;
    for (uint32_t i = 0; i < row.Length(); ++i) {
        auto value = row.Get(i);
        if (!value.IsNumber()) {
            Napi::TypeError::New(info.Env(), "Invalid queued velocity").ThrowAsJavaScriptException();
            return info.Env().Undefined();
        }
        double velocity = value.As<Napi::Number>().DoubleValue();
        if (!(velocity >= 0 && velocity <= 127 && std::floor(velocity) == velocity)) {
            Napi::TypeError::New(info.Env(), "Invalid queued velocity").ThrowAsJavaScriptException();
            return info.Env().Undefined();
        }
        steps.push_back(static_cast<unsigned char>(velocity));
    }
    std::lock_guard<std::mutex> lock(engineMutex);
    const auto applied = appliedPatterns.find(id);
    if (applied != appliedPatterns.end() && applied->second.slot == slot) {
        return info.Env().Undefined();
    }
    pendingPatterns[id] = {slot, std::move(steps)};
    return info.Env().Undefined();
}

Napi::Value CancelQueuedPattern(const Napi::CallbackInfo& info) {
    const int id = info[0].As<Napi::Number>().Int32Value();
    std::lock_guard<std::mutex> lock(engineMutex);
    pendingPatterns.erase(id);
    return info.Env().Undefined();
}

Napi::Array TakeAppliedPatterns(const Napi::CallbackInfo& info) {
    std::lock_guard<std::mutex> lock(engineMutex);
    auto result = Napi::Array::New(info.Env(), appliedPatterns.size());
    uint32_t index = 0;
    for (const auto& item : appliedPatterns) {
        auto entry = Napi::Object::New(info.Env());
        entry.Set("id", Napi::Number::New(info.Env(), item.first));
        entry.Set("slot", Napi::Number::New(info.Env(), item.second.slot));
        result.Set(index++, entry);
    }
    appliedPatterns.clear();
    return result;
}

// MIDI port API

Napi::Value OpenMidiPort(const Napi::CallbackInfo& info) {
    std::string name =
        info[0].As<Napi::String>().Utf8Value();

    bool existing =
        info[1].As<Napi::Boolean>().Value();

    std::lock_guard<std::mutex> lock(engineMutex);

    try {
        closeMidi();

#ifdef _WIN32
        if (!existing) {
            const char* dllPath = std::getenv("VIRTUALMIDI_DLL");

            if (!dllPath) {
#ifdef _WIN64
                dllPath = "teVirtualMIDI64.dll";
#else
                dllPath = "teVirtualMIDI32.dll";
#endif
            }

            virtualMidiDll = LoadLibraryA(dllPath);

            if (!virtualMidiDll) {
                throw std::runtime_error(
                    "virtualMIDI DLL not found"
                );
            }

            createPortFn = reinterpret_cast<CreatePortFn>(
                GetProcAddress(
                    virtualMidiDll,
                    "virtualMIDICreatePortEx2"
                )
            );

            sendDataFn = reinterpret_cast<SendDataFn>(
                GetProcAddress(
                    virtualMidiDll,
                    "virtualMIDISendData"
                )
            );

            closePortFn = reinterpret_cast<ClosePortFn>(
                GetProcAddress(
                    virtualMidiDll,
                    "virtualMIDIClosePort"
                )
            );

            if (!createPortFn || !sendDataFn || !closePortFn) {
                throw std::runtime_error(
                    "Invalid virtualMIDI DLL"
                );
            }

            int length = MultiByteToWideChar(
                CP_UTF8, 0, name.c_str(), -1, nullptr, 0
            );

            if (length <= 0) {
                throw std::runtime_error("Invalid port name");
            }

            std::wstring wideName(length, L'\0');

            MultiByteToWideChar(
                CP_UTF8,
                0,
                name.c_str(),
                -1,
                wideName.data(),
                length
            );

            virtualPort = createPortFn(
                wideName.c_str(),
                nullptr,
                0,
                65535,
                8 | 2
            );

            if (!virtualPort) {
                throw std::runtime_error(
                    "Could not create virtual MIDI port"
                );
            }

            return info.Env().Undefined();
        }
#endif

        midiOut = std::make_unique<RtMidiOut>();

        if (existing) {
            bool found = false;

            for (
                unsigned int i = 0;
                i < midiOut->getPortCount();
                i++
            ) {
                if (midiOut->getPortName(i) == name) {
                    midiOut->openPort(i);
                    found = true;
                    break;
                }
            }

            if (!found) {
                throw std::runtime_error(
                    "Existing MIDI port not found"
                );
            }

        } else {
            midiOut->openVirtualPort(name);
        }

    } catch (const std::exception& e) {
        try {
            closeMidi();
        } catch (...) {}

        Napi::Error::New(info.Env(), e.what())
            .ThrowAsJavaScriptException();
    }

    return info.Env().Undefined();
}

Napi::Value CloseMidiPort(const Napi::CallbackInfo& info) {
    std::lock_guard<std::mutex> lock(engineMutex);

    try {
        closeMidi();
    } catch (const std::exception& e) {
        Napi::Error::New(info.Env(), e.what())
            .ThrowAsJavaScriptException();
    }

    return info.Env().Undefined();
}

Napi::Value Silence(const Napi::CallbackInfo& info) {
    std::lock_guard<std::mutex> lock(engineMutex);

    try {
        silence();
    } catch (const std::exception& e) {
        Napi::Error::New(info.Env(), e.what())
            .ThrowAsJavaScriptException();
    }

    return info.Env().Undefined();
}

Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set("hello", Napi::Function::New(env, Hello));
    exports.Set("enableLink", Napi::Function::New(env, EnableLink));
    exports.Set("setBpm", Napi::Function::New(env, SetBpm));
    exports.Set("getBpm", Napi::Function::New(env, GetBpm));
    exports.Set("getPeers", Napi::Function::New(env, GetPeers));
    exports.Set("setPlaying", Napi::Function::New(env, SetPlaying));
    exports.Set("isPlaying", Napi::Function::New(env, IsPlaying));
    exports.Set("getBeat", Napi::Function::New(env, GetBeat));
    exports.Set("getPhase", Napi::Function::New(env, GetPhase));

    exports.Set("startEngine", Napi::Function::New(env, StartEngine));
    exports.Set("shutdown", Napi::Function::New(env, Shutdown));
    exports.Set("getCurrentStep", Napi::Function::New(env, GetCurrentStep));
    exports.Set("setPattern", Napi::Function::New(env, SetPattern));
    exports.Set("queuePattern", Napi::Function::New(env, QueuePattern));
    exports.Set("cancelQueuedPattern", Napi::Function::New(env, CancelQueuedPattern));
    exports.Set("takeAppliedPatterns", Napi::Function::New(env, TakeAppliedPatterns));

    exports.Set("openMidiPort", Napi::Function::New(env, OpenMidiPort));
    exports.Set("closeMidiPort", Napi::Function::New(env, CloseMidiPort));
    exports.Set("silence", Napi::Function::New(env, Silence));

    env.AddCleanupHook([]() {
        shutdownEngine();
    });

    return exports;
}

NODE_API_MODULE(engine, Init)