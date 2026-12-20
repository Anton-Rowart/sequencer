#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <atomic>
#include <cmath>

class Sequencer final : public juce::AudioProcessor {
public:
    static constexpr int trackCount = 8;
    static constexpr int stepCount = 8;
    std::array<std::array<std::atomic<bool>, stepCount>, trackCount> steps{};
    std::array<std::atomic<int>, trackCount> notes;
    std::atomic<int> current{-1};

    Sequencer() : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)) {
        const int defaults[] = {36, 38, 42, 46, 39, 45, 37, 56};
        for (int i = 0; i < trackCount; ++i) notes[(size_t) i] = defaults[i];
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
    void prepareToPlay(double rate, int) override { sampleRate = rate; lastStep = -1; sounding.fill(false); }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layout) const override {
        return layout.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }
    void processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) override {
        juce::ScopedNoDenormals noDenormals;
        audio.clear();
        auto position = getPlayHead() ? getPlayHead()->getPosition() : juce::Optional<juce::AudioPlayHead::PositionInfo>{};
        if (!position || !position->getIsPlaying() || !position->getPpqPosition() || !position->getBpm()) {
            for (int note = 0; note < 128; ++note) {
                if (sounding[(size_t) note]) midi.addEvent(juce::MidiMessage::noteOff(10, note), 0);
            }
            sounding.fill(false);
            lastStep = -1;
            current = -1;
            return;
        }
        const auto ppq = *position->getPpqPosition();
        const auto bpm = *position->getBpm();
        if (bpm <= 0 || sampleRate <= 0) return;
        const auto quarterPerSample = bpm / (60.0 * sampleRate);
        for (int sample = 0; sample < audio.getNumSamples(); ++sample) {
            const auto absoluteStep = (long long) std::floor((ppq + sample * quarterPerSample) * 4.0 + 1.0e-9);
            if (absoluteStep == lastStep) continue;
            for (int note = 0; note < 128; ++note) {
                if (sounding[(size_t) note]) midi.addEvent(juce::MidiMessage::noteOff(10, note), sample);
            }
            sounding.fill(false);
            const int step = (int) ((absoluteStep % stepCount + stepCount) % stepCount);
            for (int track = 0; track < trackCount; ++track) {
                const int note = notes[(size_t) track].load();
                if (steps[(size_t) track][(size_t) step].load() && !sounding[(size_t) note]) {
                    midi.addEvent(juce::MidiMessage::noteOn(10, note, (juce::uint8) 127), sample);
                    sounding[(size_t) note] = true;
                }
            }
            current = step;
            lastStep = absoluteStep;
        }
    }
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
    void getStateInformation(juce::MemoryBlock& dest) override {
        juce::XmlElement root("LAV");
        for (int t = 0; t < trackCount; ++t) {
            auto* row = root.createNewChildElement("Track");
            row->setAttribute("note", notes[(size_t) t].load());
            for (int s = 0; s < stepCount; ++s) row->setAttribute("s" + juce::String(s), steps[(size_t) t][(size_t) s].load());
        }
        copyXmlToBinary(root, dest);
    }
    void setStateInformation(const void* data, int size) override {
        auto root = getXmlFromBinary(data, size);
        if (!root || !root->hasTagName("LAV")) return;
        int t = 0;
        for (auto* row : root->getChildIterator()) {
            if (t >= trackCount) break;
            if (!row->hasTagName("Track")) continue;
            notes[(size_t) t] = juce::jlimit(0, 127, row->getIntAttribute("note", 36));
            for (int s = 0; s < stepCount; ++s) steps[(size_t) t][(size_t) s] = row->getBoolAttribute("s" + juce::String(s));
            ++t;
        }
    }
private:
    double sampleRate = 44100;
    long long lastStep = -1;
    std::array<bool, 128> sounding{};
};

class Editor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit Editor(Sequencer& p) : AudioProcessorEditor(&p), processor(p) {
        for (int t = 0; t < 8; ++t) {
            labels[(size_t) t].setText("Note " + juce::String(processor.notes[(size_t) t].load()), juce::dontSendNotification);
            labels[(size_t) t].setColour(juce::Label::textColourId, juce::Colours::lightgrey);
            addAndMakeVisible(labels[(size_t) t]);
            for (int s = 0; s < 8; ++s) {
                auto& pad = pads[(size_t) t][(size_t) s];
                addAndMakeVisible(pad);
                pad.onClick = [this, t, s] {
                    auto& step = processor.steps[(size_t) t][(size_t) s];
                    step = !step.load();
                    update();
                };
            }
        }
        setSize(660, 440);
        startTimerHz(30);
        update();
    }
    void paint(juce::Graphics& g) override { g.fillAll(juce::Colour(0xff171b1d)); }
    void resized() override {
        for (int t = 0; t < 8; ++t) {
            labels[(size_t) t].setBounds(16, 15 + t * 52, 76, 44);
            for (int s = 0; s < 8; ++s) pads[(size_t) t][(size_t) s].setBounds(96 + s * 68, 15 + t * 52, 60, 44);
        }
    }
private:
    void timerCallback() override { update(); }
    void update() {
        for (int t = 0; t < 8; ++t) for (int s = 0; s < 8; ++s) {
            auto& pad = pads[(size_t) t][(size_t) s];
            const bool on = processor.steps[(size_t) t][(size_t) s].load();
            pad.setColour(juce::TextButton::buttonColourId, on ? juce::Colours::coral : juce::Colour(0xff343c40));
            pad.setButtonText(processor.current.load() == s ? "·" : "");
        }
    }
    Sequencer& processor;
    std::array<juce::Label, 8> labels;
    std::array<std::array<juce::TextButton, 8>, 8> pads;
};
juce::AudioProcessorEditor* Sequencer::createEditor() { return new Editor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Sequencer(); }
