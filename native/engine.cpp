#include <napi.h>
#include <ableton/Link.hpp>
#include <RtMidi.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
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
static std::atomic<int> currentStep{-1};

static std::thread playbackThread;
static std::mutex engineMutex;

static int mode = 4;

static const unsigned char notes[] = {
    36, 38, 42, 46, 39, 45, 37, 56
};

static std::vector<std::vector<bool>> steps(
    4, std::vector<bool>(16, false)
);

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

    if (midiOut && midiOut->isPortOpen()) {
        midiOut->sendMessage(&message);
    }
}

static void silence() {
    for (auto note : notes) {
        sendMidi(0x89, note, 0);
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

    bool initialized = false;
    bool wasPlaying = false;

    while (active.load()) {
        try {
            auto state = abletonLink.captureAppSessionState();
            auto now = abletonLink.clock().micros();

            bool playing = state.isPlaying();

            {
                std::lock_guard<std::mutex> lock(engineMutex);

                if (playing) {
                    int stepsPerBar = 64 / mode;
                    double stepsPerBeat = stepsPerBar / 4.0;

                    double beat = state.beatAtTime(now, 4.0);

                    long long absoluteStep =
                        static_cast<long long>(
                            std::floor(beat * stepsPerBeat)
                        );

                    if (!initialized) {
                        lastAbsoluteStep = absoluteStep;
                        initialized = true;
                    }

                    if (absoluteStep != lastAbsoluteStep) {
                        lastAbsoluteStep = absoluteStep;

                        int step = static_cast<int>(
                            ((absoluteStep % stepsPerBar)
                            + stepsPerBar) % stepsPerBar
                        );

                        silence();

                        for (int track = 0; track < mode; track++) {
                            if (steps[track][step]) {
                                sendMidi(
                                    0x99,
                                    notes[track],
                                    127
                                );
                            }
                        }

                        currentStep.store(step);
                    }

                } else {
                    if (wasPlaying) {
                        silence();
                    }

                    currentStep.store(-1);
                    initialized = false;
                }

                wasPlaying = playing;
            }

        } catch (...) {
            currentStep.store(-1);
            initialized = false;
        }

        std::this_thread::sleep_for(
            std::chrono::microseconds(250)
        );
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
        currentStep.load()
    );
}

Napi::Value SetPattern(const Napi::CallbackInfo& info) {
    int nextMode = info[0].As<Napi::Number>().Int32Value();

    if (nextMode != 4 && nextMode != 8) {
        Napi::Error::New(info.Env(), "Invalid mode")
            .ThrowAsJavaScriptException();

        return info.Env().Undefined();
    }

    auto input = info[1].As<Napi::Array>();

    if (input.Length() != static_cast<uint32_t>(nextMode)) {
        Napi::Error::New(info.Env(), "Invalid pattern")
            .ThrowAsJavaScriptException();

        return info.Env().Undefined();
    }

    std::vector<std::vector<bool>> nextSteps;

    for (int track = 0; track < nextMode; track++) {
        auto row = input.Get(track).As<Napi::Array>();

        if (row.Length() != static_cast<uint32_t>(64 / nextMode)) {
            Napi::Error::New(info.Env(), "Invalid track length")
                .ThrowAsJavaScriptException();

            return info.Env().Undefined();
        }

        std::vector<bool> nextRow;

        for (uint32_t step = 0; step < row.Length(); step++) {
            nextRow.push_back(
                row.Get(step).As<Napi::Boolean>().Value()
            );
        }

        nextSteps.push_back(nextRow);
    }

    {
        std::lock_guard<std::mutex> lock(engineMutex);

        mode = nextMode;
        steps = std::move(nextSteps);
    }

    return info.Env().Undefined();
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

    exports.Set("openMidiPort", Napi::Function::New(env, OpenMidiPort));
    exports.Set("closeMidiPort", Napi::Function::New(env, CloseMidiPort));
    exports.Set("silence", Napi::Function::New(env, Silence));

    env.AddCleanupHook([]() {
        shutdownEngine();
    });

    return exports;
}

NODE_API_MODULE(engine, Init)