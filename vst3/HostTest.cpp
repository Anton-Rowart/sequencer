#undef NDEBUG
#include <juce_audio_utils/juce_audio_utils.h>
#include "PatternIO.h"
#include <cassert>
#include <cstdio>

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
class Host final : public juce::AudioPlayHead {
public:
    double beat = 0.0;
    bool playing = true;
    juce::Optional<PositionInfo> getPosition() const override {
        PositionInfo p;
        p.setBpm(120.0);
        p.setPpqPosition(beat);
        p.setIsPlaying(playing);
        return p;
    }
};
int main() {
    juce::ScopedJuceInitialiser_GUI gui;
    std::unique_ptr<juce::AudioProcessor> processor(createPluginFilter());
    lav::Project project;
    assert(project.addTrack(0));
    auto& track = project.tracks[0];
    track.note = 43;
    track.patterns[0]->steps[0] = 128;
    track.patterns[0]->steps[2] = 67;
    auto json = juce::JSON::toString(lav::projectToVar(project, 16, 120));
    processor->setStateInformation(json.toRawUTF8(), (int) json.getNumBytesAsUTF8());
    Host host;
    processor->setPlayHead(&host);
    processor->prepareToPlay(48000, 128);
    juce::AudioBuffer<float> audio(2, 128);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 50, (juce::uint8) 127), 0);
    processor->processBlock(audio, midi);
    int ons = 0;
    for (auto item : midi) { auto msg = item.getMessage(); if (msg.isNoteOn()) { ++ons; assert(msg.getNoteNumber() == 43); } }
    assert(ons == 1);
    host.beat = 0.5; midi.clear();
    processor->processBlock(audio, midi);
    bool off = false, next = false;
    for (auto item : midi) { auto msg = item.getMessage(); if (msg.isNoteOff() && msg.getNoteNumber() == 43) off = true; if (msg.isNoteOn() && msg.getNoteNumber() == 43 && msg.getVelocity() == 67) next = true; }
    assert(off && next);
    host.playing = false; midi.clear();
    processor->processBlock(audio, midi);
    off = false;
    for (auto item : midi) if (item.getMessage().isNoteOff() && item.getMessage().getNoteNumber() == 43) off = true;
    assert(off);
    // A second processor in bridge mode publishes LEDs separately from notes.
    std::unique_ptr<juce::AudioProcessor> bridge(createPluginFilter());
    auto bridgeState = juce::JSON::parse(json);
    bridgeState.getDynamicObject()->setProperty("ledBridge", true);
    auto bridgeJson = juce::JSON::toString(bridgeState);
    bridge->setStateInformation(bridgeJson.toRawUTF8(), (int) bridgeJson.getNumBytesAsUTF8());
    bridge->setPlayHead(&host);
    bridge->prepareToPlay(48000, 128);
    juce::MessageManager::getInstance()->runDispatchLoopUntil(200);
    midi.clear();
    bridge->processBlock(audio, midi);
    int ledEvents = 0;
    for (auto item : midi) { auto msg = item.getMessage(); assert(msg.getChannel() == 7); assert(msg.getNoteNumber() < 64); ++ledEvents; }
    assert(ledEvents == 64);
    midi.clear();
    bridge->processBlock(audio, midi);
    assert(midi.isEmpty());
    juce::MemoryBlock savedBridge;
    bridge->getStateInformation(savedBridge);
    auto restored = juce::JSON::parse(juce::String::fromUTF8((const char*) savedBridge.getData(), (int) savedBridge.getSize()));
    assert((bool) restored.getProperty("ledBridge", false));
    std::puts("Host transport, MIDI filtering and isolated LED bridge passed");
}
