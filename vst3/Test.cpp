#undef NDEBUG
#include <juce_audio_utils/juce_audio_utils.h>
#include <cassert>
#include <memory>

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

class Host : public juce::AudioPlayHead {
public:
    PositionInfo position;
    juce::Optional<PositionInfo> getPosition() const override { return position; }
};

int main() {
    juce::ScopedJuceInitialiser_GUI init;
    std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());
    auto xml = std::make_unique<juce::XmlElement>("LAV");
    auto* row = xml->createNewChildElement("Track");
    row->setAttribute("note", 36);
    row->setAttribute("s0", true);
    juce::MemoryBlock state;
    juce::AudioProcessor::copyXmlToBinary(*xml, state);
    p->setStateInformation(state.getData(), (int) state.getSize());
    juce::MemoryBlock saved;
    p->getStateInformation(saved);
    auto parsed = juce::AudioProcessor::getXmlFromBinary(saved.getData(), (int) saved.getSize());
    assert(parsed && parsed->getFirstChildElement()->getBoolAttribute("s0"));
    Host host;
    host.position.setBpm(120);
    host.position.setPpqPosition(0.0);
    host.position.setIsPlaying(true);
    p->setPlayHead(&host);
    p->prepareToPlay(48000, 512);
    juce::AudioBuffer<float> audio(2, 512);
    juce::MidiBuffer midi;
    p->processBlock(audio, midi);
    assert(midi.getNumEvents() == 1);
    assert((*midi.begin()).getMessage().isNoteOn());
    assert((*midi.begin()).getMessage().getNoteNumber() == 36);
    host.position.setIsPlaying(false);
    midi.clear();
    p->processBlock(audio, midi);
    assert(midi.getNumEvents() == 1 && (*midi.begin()).getMessage().isNoteOff());
    p->releaseResources();
    std::puts("Host timing, MIDI note on/off and state round-trip passed");
}
