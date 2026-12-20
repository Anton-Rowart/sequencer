#include <juce_audio_utils/juce_audio_utils.h>
#include <BinaryData.h>
#include "SequencerModel.h"
#include "PatternIO.h"
#include <mutex>
#include <map>
#include <vector>
#include <array>
#include <atomic>
#include <cmath>

// An experimental in-process bridge separates LED events from musical MIDI.
// The host must load both instances in the same plugin process.
struct SharedLedState {
    std::array<std::atomic<int>, 64> pads{};
    std::atomic<unsigned> revision{0};
};
static SharedLedState sharedLeds;

class Sequencer final : public juce::AudioProcessor,
                        private juce::MidiInputCallback,
                        private juce::AsyncUpdater,
                        private juce::Timer {
public:
    std::atomic<long long> current{-1};
    std::atomic<bool> ledBridge{false};
    std::mutex modelMutex;
    lav::Project project;
    lav::Controller controller{project};
    bool showColors = false;
    bool showPlayhead = false;
    bool screenColors = false;
    bool screenPlayhead = false;
    bool hardwareColors = false;
    bool hardwarePlayhead = false;
    struct HeldPad {
        std::shared_ptr<lav::TrackPlayback> track;
        int step = 0;
        int velocity = 127;
        int pattern = 0;
        double started = 0;
        std::uint64_t order = 0;
        bool adjusted = false;
    };
    std::map<int, HeldPad> heldPads;
    std::uint64_t heldOrder = 0;
    std::atomic<int> stepsPerBar{16};

    Sequencer() : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)) {
        midiEvents.reserve(256);
        const int notes[] = {36, 38, 42, 46, 39, 45, 37, 56};
        const int colors[] = {5, 9, 13, 21, 37, 45, 57};
        for (int i = 0; i < 4; ++i) {
            project.addTrack(0);
            auto& track = project.tracks.back();
            track.setLength(16);
            track.note = notes[i];
            track.color = colors[i];
        }
        publish();
        ledCache.fill(-1);
        bridgeCache.fill(-1);
        startTimerHz(30);
    }

    void synchronisePlayback() {
        for (auto& track : project.tracks) {
            track.activePattern = track.playback->active.load();
            track.queuedPattern = track.playback->queued.load();
        }
    }

    void publish() {
        std::shared_ptr<const lav::Project> next = std::make_shared<lav::Project>(project);
        std::atomic_store(&snapshot, std::move(next));
    }

    std::shared_ptr<const lav::Project> playbackSnapshot() const {
        return std::atomic_load(&snapshot);
    }

    ~Sequencer() override {
        stopTimer();
        disconnectController();
        cancelPendingUpdate();
    }
    double linkTempo() const { return hostTempo.load(); }
    bool linkPlaying() const { return hostPlaying.load(); }
    void handleAction(const juce::var& action) {
        const auto type = action.getProperty("type", {}).toString();
        if (type == "led-bridge") {
            ledBridge.store(static_cast<bool>(action.getProperty("value", false)));
            bridgeReset.fetch_add(1);
            return;
        }
        if (type == "disconnect") { disconnectController(); return; }

        {
            std::lock_guard<std::mutex> lock(modelMutex);
            synchronisePlayback();
            const int t = static_cast<int>(action.getProperty("t", -1));
            const int value = static_cast<int>(action.getProperty("value", -1));
            const int requestedPage = static_cast<int>(action.getProperty("page", -1));
            lav::Track* track = t >= 0 && static_cast<std::size_t>(t) < project.tracks.size()
                                    ? &project.tracks[static_cast<std::size_t>(t)] : nullptr;
            std::shared_ptr<lav::TrackPlayback> queueAfterPublish;
            int queuedSlot = -1;

            if (type == "pad" && track && requestedPage == project.currentPage && track->page == project.currentPage) {
                const int step = static_cast<int>(action.getProperty("s", -1));
                if (step >= 0 && step < track->length && track->patterns[track->activePattern]) {
                    auto& cell = track->patterns[track->activePattern]->steps[static_cast<std::size_t>(step)];
                    cell = cell ? 0 : 128;
                }
            } else if (type == "page") {
                if (value >= 0 && value < project.pageCount) { project.currentPage = value; controller.selected = -1; }
            } else if (type == "navigate") {
                controller.navigate(static_cast<int>(action.getProperty("direction", 0)));
            } else if (type == "select-track") {
                controller.select(static_cast<int>(action.getProperty("direction", 0)), juce::Time::getMillisecondCounterHiRes());
            } else if (type == "mute-track") {
                controller.mute(juce::Time::getMillisecondCounterHiRes());
            } else if (type == "preview") {
                const auto mode = action.getProperty("mode", {}).toString();
                const bool pressed = static_cast<bool>(action.getProperty("pressed", false));
                if (mode == "colors") {
                    screenColors = pressed;
                    if (pressed) heldPads.clear();
                }
                if (mode == "playhead") screenPlayhead = pressed;
                showColors = screenColors || hardwareColors;
                showPlayhead = screenPlayhead || hardwarePlayhead;
            } else if (type == "select-pattern" && track && requestedPage == project.currentPage && track->page == project.currentPage) {
                const int slot = static_cast<int>(action.getProperty("slot", -1));
                if (slot >= 0 && slot < lav::patternCount) {
                    const bool playing = linkPlaying();
                    if (track->selectPattern(slot, playing)) {
                        queueAfterPublish = track->playback;
                        if (playing && slot != track->activePattern) queuedSlot = slot;
                        else {
                            track->playback->active.store(track->activePattern);
                            track->playback->queued.store(-1);
                        }
                    }
                }
            } else if (type == "add-page") {
                project.currentPage = project.pageCount++;
                controller.selected = -1;
            } else if (type == "add-track" && requestedPage == project.currentPage) {
                static const int notes[] = {36, 38, 42, 46, 39, 45, 37, 56};
                static const int colors[] = {5, 9, 13, 21, 37, 45, 57};
                const auto count = project.tracks.size();
                const auto next = std::find_if(project.tracks.begin(), project.tracks.end(),
                    [&](const lav::Track& item) { return item.page > project.currentPage; });
                const auto insertion = static_cast<std::size_t>(next - project.tracks.begin());
                if (project.addTrack(project.currentPage)) {
                    project.tracks[insertion].note = notes[count % 8];
                    project.tracks[insertion].color = colors[count % 7];
                }
            } else if (type == "remove-track" && track && track->page == project.currentPage) {
                project.tracks.erase(project.tracks.begin() + t);
                controller.selected = -1;
            } else if (type == "track-length" && track && track->page == project.currentPage) {
                project.resizeTrack(static_cast<std::size_t>(t), value);
            } else if (type == "held-velocity" && track && value >= 1 && value <= 127) {
                const int step = static_cast<int>(action.getProperty("s", -1));
                for (auto& pair : heldPads) {
                    auto& held = pair.second;
                    if (held.track == track->playback && held.step == step) { held.velocity = value; held.adjusted = true; }
                }
            } else if (type == "track-note" && track && value >= 0 && value <= 127) {
                track->note = value;
            } else if (type == "track-velocity" && track && value >= 1 && value <= 127) {
                track->velocity = value;
                for (auto& pattern : track->patterns) if (pattern)
                    for (auto& cell : pattern->steps) if (cell) cell = 128;
            } else if (type == "color" && track && (value == 5 || value == 9 || value == 13 ||
                       value == 21 || value == 37 || value == 45 || value == 57)) {
                track->color = value;
            } else if (type == "clear") {
                for (auto& item : project.tracks)
                    for (auto& pattern : item.patterns)
                        if (pattern) pattern->steps.fill(0);
            }

            publish();
            if (queueAfterPublish) queueAfterPublish->queued.store(queuedSlot);
        }
    }


    juce::var availablePorts() const {
        auto result = std::make_unique<juce::DynamicObject>();
        juce::Array<juce::var> inputs, outputs;
        for (const auto& device : juce::MidiInput::getAvailableDevices()) inputs.add(device.name);
        for (const auto& device : juce::MidiOutput::getAvailableDevices()) outputs.add(device.name);
        result->setProperty("inputs", inputs);
        result->setProperty("outputs", outputs);
        return juce::var(result.release());
    }

    juce::String connectController(int inputIndex, int outputIndex) {
        disconnectController();
        auto inputs = juce::MidiInput::getAvailableDevices();
        auto outputs = juce::MidiOutput::getAvailableDevices();
        if (inputIndex < -1 || inputIndex >= inputs.size() || outputIndex < -1 || outputIndex >= outputs.size())
            return "MIDI device list changed; refresh and select again";
        if (inputIndex >= 0) {
            midiInput = juce::MidiInput::openDevice(inputs[inputIndex].identifier, this);
            if (!midiInput) { disconnectController(); return "Could not open controller input"; }
        }
        if (outputIndex >= 0) {
            midiOutput = juce::MidiOutput::openDevice(outputs[outputIndex].identifier);
            if (!midiOutput) { disconnectController(); return "Could not open controller output"; }
        }
        ledCache.fill(-1);
        buttonCache.fill(-1);
        directInput.store(midiInput != nullptr);
        if (midiInput) midiInput->start();
        renderController();
        return "Controller connected";
    }

    void disconnectController() {
        directInput.store(false);
        if (midiInput) { midiInput->stop(); midiInput.reset(); }
        if (midiOutput) {
            for (int pad = 0; pad < 64; ++pad)
                midiOutput->sendMessageNow(juce::MidiMessage::noteOn(7, pad, static_cast<juce::uint8>(0)));
            for (int note = 100; note < 108; ++note)
                midiOutput->sendMessageNow(juce::MidiMessage::noteOn(1, note, static_cast<juce::uint8>(0)));
            for (int note : {0x70, 0x75, 0x76})
                midiOutput->sendMessageNow(juce::MidiMessage::noteOn(1, note, static_cast<juce::uint8>(0)));
            midiOutput.reset();
        }
        {
            std::lock_guard<std::mutex> lock(modelMutex);
            heldPads.clear();
            hardwareColors = hardwarePlayhead = false;
            showColors = screenColors;
            showPlayhead = screenPlayhead;
            controller.selected = -1;
        }
        ledCache.fill(-1);
    }

    void timerCallback() override {
        {
            std::lock_guard<std::mutex> lock(modelMutex);
            synchronisePlayback();
            controller.tick(static_cast<std::int64_t>(juce::Time::getMillisecondCounterHiRes()));
            if (!linkPlaying()) {
                current.store(-1);
                bool changed = false;
                for (auto& track : project.tracks) {
                    auto queued = track.playback->queued.exchange(-1);
                    if (queued >= 0 && queued < lav::patternCount && track.patterns[static_cast<std::size_t>(queued)]) {
                        track.playback->active.store(queued);
                        track.activePattern = queued;
                        track.queuedPattern = -1;
                        changed = true;
                    }
                }
                if (changed) publish();
            }
        }
        renderController();
    }

    void handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage& message) override {
        if (message.getRawDataSize() < 3) return;
        const auto* bytes = message.getRawData();
        {
            std::lock_guard<std::mutex> lock(midiEventsMutex);
            if (midiEvents.size() < 256) midiEvents.push_back({bytes[0], bytes[1], bytes[2]});
        }
        triggerAsyncUpdate();
    }

    void handleAsyncUpdate() override {
        std::vector<std::array<int, 3>> events;
        {
            std::lock_guard<std::mutex> lock(midiEventsMutex);
            events.swap(midiEvents);
        }
        for (const auto& event : events) processControllerMessage(event[0], event[1], event[2]);
        renderController();
    }

    void processControllerMessage(int status, int note, int velocity) {
        if (status == 0xb0 && note == 0x30) {
            std::lock_guard<std::mutex> lock(modelMutex);
            HeldPad* latest = nullptr;
            for (auto& item : heldPads)
                if (!latest || item.second.order > latest->order) latest = &item.second;
            if (latest) { latest->velocity = juce::jlimit(1, 127, velocity); latest->adjusted = true; }
            return;
        }
        if (status != 0x90 && status != 0x80) return;
        const bool pressed = status == 0x90 && velocity > 0;
        if (note >= 0 && note < 64) {
            if (!pressed) { releasePad(note); return; }
            int trackIndex = -1, step = -1;
            bool patterns = false;
            {
                std::lock_guard<std::mutex> lock(modelMutex);
                if (heldPads.count(note)) return;
                synchronisePlayback();
                const int row = 7 - note / 8;
                auto lane = controller.laneAt(row);
                if (!lane) return;
                auto& track = project.tracks[lane->first];
                patterns = showColors;
                trackIndex = static_cast<int>(lane->first);
                step = lane->second + note % 8;
                if (patterns) {
                    if (lane->second != 0) return;
                } else {
                    if (step >= track.length || !track.patterns[track.activePattern]) return;
                    const auto cell = track.patterns[track.activePattern]->steps[static_cast<std::size_t>(step)];
                    heldPads[note] = {track.playback, step, cell && cell != 128 ? cell : track.velocity,
                                      track.activePattern, juce::Time::getMillisecondCounterHiRes(), ++heldOrder, false};
                    return;
                }
            }
            if (patterns) {
                auto action = std::make_unique<juce::DynamicObject>();
                action->setProperty("type", "select-pattern");
                action->setProperty("t", trackIndex);
                action->setProperty("slot", note % 8);
                action->setProperty("page", project.currentPage);
                handleAction(juce::var(action.release()));
            }
            return;
        }
        if (note == 0x75 || note == 0x76) {
            std::lock_guard<std::mutex> lock(modelMutex);
            if (note == 0x75) hardwarePlayhead = pressed;
            else { hardwareColors = pressed; if (pressed) heldPads.clear(); }
            showColors = screenColors || hardwareColors;
            showPlayhead = screenPlayhead || hardwarePlayhead;
            return;
        }
        if (!pressed) return;
        auto action = std::make_unique<juce::DynamicObject>();
        if (note == 0x72) action->setProperty("type", "mute-track");
        else if (note == 0x68 || note == 0x69) {
            action->setProperty("type", "select-track");
            action->setProperty("direction", note == 0x69 ? 1 : -1);
        } else if (note == 0x6a || note == 0x6b) {
            action->setProperty("type", "navigate");
            action->setProperty("direction", note == 0x6b ? 1 : -1);
        } else return;
        handleAction(juce::var(action.release()));
    }

    void releasePad(int note) {
        std::lock_guard<std::mutex> lock(modelMutex);
        auto found = heldPads.find(note);
        if (found == heldPads.end()) return;
        auto held = found->second;
        heldPads.erase(found);
        synchronisePlayback();
        auto track = std::find_if(project.tracks.begin(), project.tracks.end(),
            [&](const lav::Track& item) { return item.playback == held.track; });
        if (track == project.tracks.end() || held.step >= track->length ||
            held.pattern != track->activePattern || !track->patterns[track->activePattern]) return;
        auto& cell = track->patterns[track->activePattern]->steps[static_cast<std::size_t>(held.step)];
        if (held.adjusted) cell = static_cast<uint8_t>(held.velocity == track->velocity ? 128 : held.velocity);
        else if (juce::Time::getMillisecondCounterHiRes() - held.started < 250 || !cell)
            cell = cell ? 0 : 128;
        publish();
    }

    void renderController() {
        if (ledBridge.load()) return;
        std::array<lav::PadLed, 64> pads;
        bool noteView, drumView;
        {
            std::lock_guard<std::mutex> lock(modelMutex);
            synchronisePlayback();
            noteView = showColors;
            drumView = showPlayhead;
            for (int row = 0; row < 8; ++row)
                for (int column = 0; column < 8; ++column)
                    pads[static_cast<std::size_t>((7 - row) * 8 + column)] =
                        controller.padLed(row, column, noteView, drumView, current.load());
        }
        for (int pad = 0; pad < 64; ++pad) {
            auto led = pads[static_cast<std::size_t>(pad)];
            int channel = led.brightness == 50 ? 3 : 7;
            int encoded = channel * 128 + led.color;
            sharedLeds.pads[static_cast<std::size_t>(pad)].store(encoded, std::memory_order_relaxed);
            if (!midiOutput || ledCache[static_cast<std::size_t>(pad)] == encoded) continue;
            ledCache[static_cast<std::size_t>(pad)] = encoded;
            midiOutput->sendMessageNow(juce::MidiMessage::noteOn(channel, pad, static_cast<juce::uint8>(led.color)));
        }
        sharedLeds.revision.fetch_add(1, std::memory_order_release);
        if (!midiOutput) return;
        for (int column = 0; column < 8; ++column) {
            const int value = current.load() >= 0 && current.load() % 8 == column ? 1 : 0;
            sendButtonLed(100 + column, value);
        }
        sendButtonLed(0x70, linkPlaying() ? 1 : 0);
        sendButtonLed(0x75, drumView ? 1 : 0);
        sendButtonLed(0x76, noteView ? 1 : 0);
    }

    void sendButtonLed(int note, int value) {
        const auto index = static_cast<std::size_t>(note - 100);
        if (buttonCache[index] == value) return;
        buttonCache[index] = value;
        midiOutput->sendMessageNow(juce::MidiMessage::noteOn(1, note, static_cast<juce::uint8>(value)));
    }

    const juce::String getName() const override { return "LAV Sequencer"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void prepareToPlay(double rate, int) override { sampleRate = rate; scheduler = lav::Scheduler{}; wasPlaying = false; current = -1; }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layout) const override {
        return layout.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }
    void processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) override {
        juce::ScopedNoDenormals noDenormals;
        audio.clear();
        if (ledBridge.load()) {
            // A separate MIDI stream keeps LED notes away from the drum instrument.
            midi.clear();
            const auto reset = bridgeReset.load();
            if (reset != seenBridgeReset) { bridgeCache.fill(-1); seenBridgeReset = reset; }
            if (sharedLeds.revision.load(std::memory_order_acquire) != 0) {
                for (int pad = 0; pad < 64; ++pad) {
                    const int encoded = sharedLeds.pads[static_cast<std::size_t>(pad)].load(std::memory_order_relaxed);
                    if (bridgeCache[static_cast<std::size_t>(pad)] == encoded) continue;
                    bridgeCache[static_cast<std::size_t>(pad)] = encoded;
                    int color = encoded % 128;
                    // Live may collapse MIDI channels. Approximate dim colors using
                    // the controller's built-in dark palette, on a fixed channel.
                    if (encoded / 128 == 3 && color != 0) {
                        switch (color) {
                            case 5: color = 6; break; case 9: color = 10; break;
                            case 13: color = 14; break; case 21: color = 22; break;
                            case 37: color = 38; break; case 45: color = 46; break;
                            case 53: color = 54; break; case 57: color = 58; break;
                        }
                    }
                    midi.addEvent(juce::MidiMessage::noteOn(7, pad, static_cast<juce::uint8>(color)), 0);
                }
            }
            return;
        }
        // Controller messages arrive through the host. Consume them rather than
        // forwarding them to the instrument along with the generated notes.
        if (!directInput.load()) {
            bool queued = false;
            std::unique_lock<std::mutex> lock(midiEventsMutex, std::try_to_lock);
            if (lock.owns_lock()) {
                for (const auto metadata : midi) {
                    const auto message = metadata.getMessage();
                    if (message.getRawDataSize() >= 3 && midiEvents.size() < 256) {
                        const auto* bytes = message.getRawData();
                        midiEvents.push_back({bytes[0], bytes[1], bytes[2]});
                        queued = true;
                    }
                }
            }
            if (queued) triggerAsyncUpdate();
        }
        midi.clear();
        auto emit = [&](int note, int velocity, int sample) {
            midi.addEvent(velocity ? juce::MidiMessage::noteOn(10, note, static_cast<juce::uint8>(velocity))
                                   : juce::MidiMessage::noteOff(10, note), sample);
        };
        auto* playhead = getPlayHead();
        auto position = playhead != nullptr ? playhead->getPosition() : juce::Optional<juce::AudioPlayHead::PositionInfo>{};
        auto bpm = position ? position->getBpm() : juce::Optional<double>{};
        auto beat = position ? position->getPpqPosition() : juce::Optional<double>{};
        const bool playing = position && position->getIsPlaying() && bpm && beat && *bpm > 0 && std::isfinite(*beat);
        hostPlaying.store(playing);
        if (bpm && *bpm > 0 && std::isfinite(*bpm)) hostTempo.store(*bpm);
        if (!playing) {
            scheduler.stop(emit);
            wasPlaying = false;
            current = -1;
            return;
        }
        // Reset held notes when the host seeks or loops, then follow its timeline.
        if (wasPlaying && std::abs(*beat - expectedBeat) > 0.02) scheduler.stop(emit);
        wasPlaying = true;
        expectedBeat = *beat + audio.getNumSamples() * *bpm / (60.0 * sampleRate);
        const auto tracks = playbackSnapshot();
        if (!tracks) return;
        scheduler.process(*tracks, *beat, *bpm, sampleRate,
                          audio.getNumSamples(), stepsPerBar.load(), 0.0, emit);
        current = scheduler.currentStep;
    }
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
    juce::var exportPattern() {
        std::lock_guard<std::mutex> lock(modelMutex);
        synchronisePlayback();
        return lav::projectToVar(project, stepsPerBar.load(), linkTempo());
    }

    bool importPattern(const juce::var& value) {
        int resolution = 16;
        double tempo = 120;
        auto decoded = lav::projectFromVar(value, resolution, tempo);
        if (!decoded) return false;
        {
            std::lock_guard<std::mutex> lock(modelMutex);
            project = std::move(*decoded);
            controller.selected = -1;
            stepsPerBar = resolution;
            publish();
        }
        juce::ignoreUnused(tempo);
        return true;
    }

    void getStateInformation(juce::MemoryBlock& dest) override {
        auto state = exportPattern();
        if (auto* object = state.getDynamicObject()) object->setProperty("ledBridge", ledBridge.load());
        const auto text = juce::JSON::toString(state);
        dest.replaceAll(text.toRawUTF8(), text.getNumBytesAsUTF8());
    }

    void setStateInformation(const void* data, int size) override {
        if (data == nullptr || size <= 0) return;
        auto value = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(data), size));
        if (importPattern(value)) {
            ledBridge.store(static_cast<bool>(value.getProperty("ledBridge", false)));
            bridgeReset.fetch_add(1);
            return;
        }
        auto root = getXmlFromBinary(data, size);
        if (!root || !root->hasTagName("LAV")) return;
        lav::Project imported;
        imported.tracks.clear();
        int t = 0;
        for (auto* row : root->getChildIterator()) {
            if (t >= 8) break;
            if (!row->hasTagName("Track")) continue;
            lav::Track track;
            track.note = juce::jlimit(0, 127, row->getIntAttribute("note", 36));
            for (int step = 0; step < 8; ++step)
                if (row->getBoolAttribute("s" + juce::String(step)))
                    track.patterns[0]->steps[static_cast<std::size_t>(step)] = 128;
            imported.tracks.push_back(std::move(track));
            ++t;
        }
        std::lock_guard<std::mutex> lock(modelMutex);
        project = std::move(imported);
        controller.selected = -1;
        stepsPerBar = 16;
        publish();
    }

private:
    std::atomic<double> hostTempo{120.0};
    std::atomic<bool> hostPlaying{false};
    std::atomic<bool> directInput{false};
    std::atomic<unsigned> bridgeReset{0};
    unsigned seenBridgeReset = 0;
    std::array<int, 64> bridgeCache{};
    bool wasPlaying = false;
    double expectedBeat = 0.0;
    std::unique_ptr<juce::MidiInput> midiInput;
    std::unique_ptr<juce::MidiOutput> midiOutput;
    std::mutex midiEventsMutex;
    std::vector<std::array<int, 3>> midiEvents;
    std::array<int, 64> ledCache{};
    std::array<int, 32> buttonCache{};
    double sampleRate = 44100;
    lav::Scheduler scheduler;
    std::shared_ptr<const lav::Project> snapshot;
};


class Editor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit Editor(Sequencer& p) : AudioProcessorEditor(&p), sequencer(p) {
        auto options = makeOptions();
        setResizable(true, true);
        setSize(900, 800);
#if JUCE_WINDOWS
        if (!juce::WebBrowserComponent::areOptionsSupported(options)) {
            browserError.setText("Microsoft Edge WebView2 Runtime is required to display the LAV interface.",
                                 juce::dontSendNotification);
            browserError.setJustificationType(juce::Justification::centred);
            addAndMakeVisible(browserError);
            return;
        }
#endif
        browser = std::make_unique<juce::WebBrowserComponent>(options);
        addAndMakeVisible(*browser);
        browser->goToURL(juce::WebBrowserComponent::getResourceProviderRoot());
        startTimerHz(30);
    }

    void resized() override {
        if (browser) browser->setBounds(getLocalBounds());
        browserError.setBounds(getLocalBounds().reduced(24));
    }

private:
    static std::optional<juce::WebBrowserComponent::Resource> resource(const juce::String& name) {
        const char* data = nullptr;
        int size = 0;
        juce::String mime;
        if (name == "/" || name == "/index.html") {
            data = BinaryData::index_html; size = BinaryData::index_htmlSize; mime = "text/html";
        } else if (name == "/renderer.js") {
            data = BinaryData::renderer_js; size = BinaryData::renderer_jsSize; mime = "text/javascript";
        } else if (name == "/bridge.js") {
            data = BinaryData::bridge_js; size = BinaryData::bridge_jsSize; mime = "text/javascript";
        } else return {};
        auto bytes = std::vector<std::byte>(static_cast<std::size_t>(size));
        std::memcpy(bytes.data(), data, static_cast<std::size_t>(size));
        return juce::WebBrowserComponent::Resource{std::move(bytes), mime};
    }

    juce::WebBrowserComponent::Options makeOptions() {
        auto options = juce::WebBrowserComponent::Options{}
            .withNativeIntegrationEnabled()
            .withResourceProvider(resource)
            .withEventListener("ready", [this](const juce::var&) { sendState(); })
            .withEventListener("action", [this](const juce::var& action) { handleAction(action); })
            .withNativeFunction("ports", [this](const juce::Array<juce::var>&, auto done) {
                done(sequencer.availablePorts());
            })
            .withNativeFunction("connect", [this](const juce::Array<juce::var>& args, auto done) {
                if (args.isEmpty()) { done("Invalid controller settings"); return; }
                auto config = args[0];
                done(sequencer.connectController(static_cast<int>(config.getProperty("input", -1)),
                                                 static_cast<int>(config.getProperty("output", -1))));
            })
            .withNativeFunction("pattern", [this](const juce::Array<juce::var>& args, auto done) {
                if (args.isEmpty()) { done("Invalid request"); return; }
                choosePattern(args[0], std::move(done));
            });
#if JUCE_WINDOWS
        options = options.withBackend(juce::WebBrowserComponent::Options::Backend::webview2);
#endif
        return options;
    }



    void choosePattern(const juce::var& request, juce::WebBrowserComponent::NativeFunctionCompletion done) {
        const bool save = request.getProperty("type", {}).toString() == "save";
        const auto name = juce::File::createLegalFileName(request.getProperty("name", "Pattern").toString());
        chooser = std::make_unique<juce::FileChooser>(save ? "Save pattern" : "Load pattern",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile(name + ".json"), "*.json");
        const int flags = save ? juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles |
                                 juce::FileBrowserComponent::warnAboutOverwriting
                               : juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
        juce::Component::SafePointer<Editor> safe(this);
        chooser->launchAsync(flags, [safe, done = std::move(done), save](const juce::FileChooser& dialog) mutable {
            if (!safe) { done("Cancelled"); return; }
            auto file = dialog.getResult();
            if (file == juce::File{}) { done("Cancelled"); return; }
            if (save) {
                if (file.getFileExtension().isEmpty()) file = file.withFileExtension(".json");
                const auto json = juce::JSON::toString(safe->sequencer.exportPattern());
                done(file.replaceWithText(json) ? "Saved: " + file.getFileNameWithoutExtension() : "Could not save pattern");
            } else {
                if (!file.existsAsFile()) { done("File not found"); return; }
                const auto data = juce::JSON::parse(file.loadFileAsString());
                done(safe->sequencer.importPattern(data) ? "Loaded: " + file.getFileNameWithoutExtension() : "Invalid pattern");
                safe->sendState();
            }
        });
    }

    void handleAction(const juce::var& action) {
        sequencer.handleAction(action);
        sendState();
    }

    void timerCallback() override { sendState(); }

    void sendState() {
        if (!browser) return;
        auto state = std::make_unique<juce::DynamicObject>();
        juce::Array<juce::var> tracks, lanes, palette, lengths;
        const int colors[] = {5, 9, 13, 21, 37, 45, 53, 57};
        const char* names[] = {"Red", "Orange", "Yellow", "Green", "Sky blue", "Blue", "Magenta", "Pink"};
        const char* hex[] = {"#ff0000", "#ff5400", "#ffff00", "#00ff00", "#00a9ff", "#0000ff", "#ff00ff", "#ff0054"};
        {
            std::lock_guard<std::mutex> lock(sequencer.modelMutex);
            sequencer.synchronisePlayback();
            auto& project = sequencer.project;
            sequencer.controller.tick(juce::Time::getMillisecondCounterHiRes());
            for (std::size_t index = 0; index < project.tracks.size(); ++index) {
                const auto& source = project.tracks[index];
                auto track = std::make_unique<juce::DynamicObject>();
                juce::Array<juce::var> steps, velocities, variants;
                for (int slot = 0; slot < lav::patternCount; ++slot) {
                    if (!source.patterns[static_cast<std::size_t>(slot)]) {
                        variants.add({});
                        continue;
                    }
                    auto variant = std::make_unique<juce::DynamicObject>();
                    juce::Array<juce::var> values;
                    for (int step = 0; step < source.length; ++step) {
                        const auto cell = source.patterns[static_cast<std::size_t>(slot)]->steps[static_cast<std::size_t>(step)];
                        values.add(cell != 0);
                        if (slot == source.activePattern) {
                            steps.add(cell != 0);
                            velocities.add(cell > 0 && cell < 128 ? juce::var(static_cast<int>(cell)) : juce::var());
                        }
                    }
                    variant->setProperty("steps", values);
                    variants.add(juce::var(variant.release()));
                }
                track->setProperty("note", source.note);
                track->setProperty("steps", steps);
                track->setProperty("stepVelocities", velocities);
                track->setProperty("velocity", source.velocity);
                track->setProperty("color", source.color);
                track->setProperty("muted", source.muted);
                while (variants.size() > 1 && variants.getLast().isVoid()) variants.removeLast();
                track->setProperty("variants", variants);
                track->setProperty("variantIndex", source.activePattern);
                track->setProperty("pendingSlot", source.queuedPattern >= 0 ? juce::var(source.queuedPattern) : juce::var());
                tracks.add(juce::var(track.release()));
                if (source.page == project.currentPage) {
                    for (int offset = 0; offset < source.length; offset += lav::gridSize) {
                        auto lane = std::make_unique<juce::DynamicObject>();
                        lane->setProperty("t", static_cast<int>(index));
                        lane->setProperty("offset", offset);
                        lanes.add(juce::var(lane.release()));
                    }
                }
            }
            state->setProperty("selectedTrack", sequencer.controller.selected);
            state->setProperty("page", project.currentPage);
            state->setProperty("pageCount", project.pageCount);
            state->setProperty("showColors", sequencer.showColors);
            state->setProperty("screenNote", sequencer.screenColors);
            state->setProperty("showPlayhead", sequencer.showPlayhead);
            const Sequencer::HeldPad* held = nullptr;
            for (const auto& pair : sequencer.heldPads)
                if (!held || pair.second.order > held->order) held = &pair.second;
            if (held) {
                auto found = std::find_if(project.tracks.begin(), project.tracks.end(),
                    [&](const lav::Track& track) { return track.playback == held->track; });
                if (found != project.tracks.end()) {
                    auto velocity = std::make_unique<juce::DynamicObject>();
                    velocity->setProperty("t", static_cast<int>(found - project.tracks.begin()));
                    velocity->setProperty("step", held->step);
                    velocity->setProperty("velocity", held->velocity);
                    state->setProperty("stepVelocity", juce::var(velocity.release()));
                }
            }
        }
        for (int t = 0; t < 8; ++t) {
            auto color = std::make_unique<juce::DynamicObject>();
            color->setProperty("id", colors[t]); color->setProperty("name", names[t]); color->setProperty("hex", hex[t]);
            palette.add(juce::var(color.release()));
        }
        for (int i = 1; i <= 16; ++i) lengths.add(i);
        lengths.add(32); lengths.add(64);
        state->setProperty("tracks", tracks);
        state->setProperty("rows", lanes);
        state->setProperty("palette", palette);
        state->setProperty("trackLengths", lengths);
        state->setProperty("running", sequencer.linkPlaying());
        state->setProperty("bpm", sequencer.linkTempo());
        state->setProperty("current", static_cast<double>(sequencer.current.load()));
        state->setProperty("ledBridge", sequencer.ledBridge.load());
        state->setProperty("version", "0.3.0-experimental");
        browser->emitEventIfBrowserIsVisible("state", juce::var(state.release()));
    }

    Sequencer& sequencer;
    std::unique_ptr<juce::WebBrowserComponent> browser;
    juce::Label browserError;
    std::unique_ptr<juce::FileChooser> chooser;
};

juce::AudioProcessorEditor* Sequencer::createEditor() { return new Editor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Sequencer(); }
