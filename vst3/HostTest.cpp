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
    // Hold pad 56, change the exposed host fader, then release: only the
    // held step should receive a custom velocity.
    auto dispatch = [&] { juce::MessageManager::getInstance()->runDispatchLoopUntil(60); };
    auto send = [&](const juce::MidiMessage& message) {
        midi.clear(); midi.addEvent(message, 0); processor->processBlock(audio, midi); dispatch();
    };
    auto parameters = processor->getParameters();
    assert(parameters.size() == 1);
    auto* fader = parameters[0];
    assert(fader->getName(64) == "Step Velocity Fader");
    send(juce::MidiMessage::noteOn(1, 56, (juce::uint8) 127));
    fader->setValueNotifyingHost(64.0f / 127.0f);
    midi.clear(); processor->processBlock(audio, midi); dispatch();
    send(juce::MidiMessage::noteOff(1, 56));
    juce::MemoryBlock saved;
    processor->getStateInformation(saved);
    auto result = juce::JSON::parse(juce::String::fromUTF8((const char*) saved.getData(), (int) saved.getSize()));
    int res = 0; double tempo = 0;
    auto restored = lav::projectFromVar(result, res, tempo);
    assert(restored && restored->tracks[0].patterns[0]->steps[0] == 64);
    // A parameter change and pad release in the same processing block
    // must still apply to the held note.
    send(juce::MidiMessage::noteOn(1, 56, (juce::uint8) 127));
    fader->setValueNotifyingHost(32.0f / 127.0f);
    send(juce::MidiMessage::noteOff(1, 56));
    processor->getStateInformation(saved);
    result = juce::JSON::parse(juce::String::fromUTF8((const char*) saved.getData(), (int) saved.getSize()));
    restored = lav::projectFromVar(result, res, tempo);
    assert(restored && restored->tracks[0].patterns[0]->steps[0] == 32);
    // CC 48 on another channel must also work, including on an empty pad.
    send(juce::MidiMessage::noteOn(1, 57, (juce::uint8) 127));
    send(juce::MidiMessage::controllerEvent(5, 48, 22));
    send(juce::MidiMessage::noteOff(1, 57));
    processor->getStateInformation(saved);
    result = juce::JSON::parse(juce::String::fromUTF8((const char*) saved.getData(), (int) saved.getSize()));
    restored = lav::projectFromVar(result, res, tempo);
    assert(restored && restored->tracks[0].patterns[0]->steps[1] == 22);
    // Releasing an existing pad without an adjustment still toggles it off.
    send(juce::MidiMessage::noteOn(1, 58, (juce::uint8) 127));
    send(juce::MidiMessage::noteOff(1, 58));
    processor->getStateInformation(saved);
    result = juce::JSON::parse(juce::String::fromUTF8((const char*) saved.getData(), (int) saved.getSize()));
    restored = lav::projectFromVar(result, res, tempo);
    assert(restored && restored->tracks[0].patterns[0]->steps[2] == 0);
    std::puts("Host transport, MIDI filtering, fader parameter and velocity editing passed");
}
