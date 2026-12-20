#undef NDEBUG
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "PatternIO.h"
#include <cassert>
#include <cstdio>
#include <memory>

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

static juce::WebBrowserComponent* findBrowser(juce::Component* component) {
    if (auto* browser = dynamic_cast<juce::WebBrowserComponent*>(component)) return browser;
    for (auto* child : component->getChildren())
        if (auto* browser = findBrowser(child)) return browser;
    return nullptr;
}

class MidiSink final : public juce::MidiInputCallback {
public:
    void handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage& message) override {
        std::lock_guard<std::mutex> lock(mutex);
        messages.push_back(message);
    }
    bool saw(int status, int note, int velocity) {
        std::lock_guard<std::mutex> lock(mutex);
        return std::any_of(messages.begin(), messages.end(), [&](const auto& msg) {
            return msg.getRawDataSize() >= 3 && msg.getRawData()[0] == status &&
                   msg.getRawData()[1] == note && msg.getRawData()[2] == velocity;
        });
    }
private:
    std::mutex mutex;
    std::vector<juce::MidiMessage> messages;
};

int main(int argc, char** argv) {
    assert(argc == 2);
    juce::ScopedJuceInitialiser_GUI gui;
    std::unique_ptr<juce::AudioProcessor> processor(createPluginFilter());
    juce::MemoryBlock oldState;
    processor->getStateInformation(oldState);
    auto old = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(oldState.getData()), (int) oldState.getSize()));
    const double bpm = (double) old.getProperty("bpm", 120);

    lav::Project original;
    assert(original.addTrack(0));
    auto& track = original.tracks[0];
    assert(track.setLength(7));
    track.note = 43;
    track.velocity = 95;
    track.patterns[0]->steps[0] = 128;
    track.patterns[0]->steps[2] = 67;
    auto json = juce::JSON::toString(lav::projectToVar(original, 16, bpm));
    processor->setStateInformation(json.toRawUTF8(), (int) json.getNumBytesAsUTF8());

    juce::DocumentWindow window("LAV Test", juce::Colours::black, juce::DocumentWindow::closeButton);
    auto* editor = processor->createEditorIfNeeded();
    assert(editor != nullptr);
    window.setContentOwned(editor, true);
    window.centreWithSize(900, 800);
    window.setVisible(true);
    juce::MessageManager::getInstance()->runDispatchLoopUntil(1500);
    auto* browser = findBrowser(editor);
    assert(browser != nullptr);
    bool uiReady = false;
    browser->evaluateJavascript(
        "Boolean(window.api && document.querySelectorAll('#grid .track').length === 8 && !document.querySelector('#grid .pad').disabled)",
        [&](juce::WebBrowserComponent::EvaluationResult result) {
            uiReady = result.getResult() && static_cast<bool>(*result.getResult());
        });
    juce::MessageManager::getInstance()->runDispatchLoopUntil(300);
    assert(uiReady);
    browser->evaluateJavascript("window.api.action({type: 'add-page'})");
    juce::MessageManager::getInstance()->runDispatchLoopUntil(500);

    juce::MemoryBlock saved;
    processor->getStateInformation(saved);
    auto decoded = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(saved.getData()), (int) saved.getSize()));
    int resolution = 0;
    double resultBpm = 0;
    auto restored = lav::projectFromVar(decoded, resolution, resultBpm);
    assert(restored);
    assert(restored->pageCount == 2);
    assert(restored->tracks.size() == 1);
    assert(restored->tracks[0].length == 7);
    assert(restored->tracks[0].note == 43);
    assert(restored->tracks[0].patterns[0]->steps[0] == 128);
    assert(restored->tracks[0].patterns[0]->steps[2] == 67);
    browser->evaluateJavascript("window.api.action({type:'page',value:0})");
    juce::MessageManager::getInstance()->runDispatchLoopUntil(150);

    MidiSink sink;
    auto source = juce::MidiOutput::createNewDevice("LAV test controller input");
    auto destination = juce::MidiInput::createNewDevice("LAV test controller output", &sink);
    assert(source && destination);
    destination->start();
    browser->evaluateJavascript(
        "window.api.ports().then(p => window.api.connect({"
        "input:p.inputs.indexOf('LAV test controller input'),"
        "output:p.outputs.indexOf('LAV test controller output')}))");
    juce::MessageManager::getInstance()->runDispatchLoopUntil(500);
    source->sendMessageNow(juce::MidiMessage::noteOn(1, 0x76, (juce::uint8) 127));
    juce::MessageManager::getInstance()->runDispatchLoopUntil(200);
    assert(sink.saw(0x96, 56, 49));
    assert(sink.saw(0x92, 57, 5));
    source->sendMessageNow(juce::MidiMessage::noteOff(1, 0x76));
    source->sendMessageNow(juce::MidiMessage::noteOn(1, 0x69, (juce::uint8) 127));
    source->sendMessageNow(juce::MidiMessage::noteOn(1, 0x72, (juce::uint8) 127));
    juce::MessageManager::getInstance()->runDispatchLoopUntil(200);
    saved.reset();
    processor->getStateInformation(saved);
    decoded = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(saved.getData()), (int) saved.getSize()));
    restored = lav::projectFromVar(decoded, resolution, resultBpm);
    assert(restored && restored->tracks[0].muted);
    source->sendMessageNow(juce::MidiMessage::noteOn(1, 0x72, (juce::uint8) 127));
    source->sendMessageNow(juce::MidiMessage::noteOn(1, 57, (juce::uint8) 127));
    source->sendMessageNow(juce::MidiMessage::controllerEvent(1, 0x30, 64));
    source->sendMessageNow(juce::MidiMessage::noteOff(1, 57));
    juce::MessageManager::getInstance()->runDispatchLoopUntil(200);
    saved.reset();
    processor->getStateInformation(saved);
    decoded = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(saved.getData()), (int) saved.getSize()));
    restored = lav::projectFromVar(decoded, resolution, resultBpm);
    assert(restored && !restored->tracks[0].muted);
    assert(restored->tracks[0].patterns[0]->steps[1] == 64);

    processor->prepareToPlay(48000, 512);
    browser->evaluateJavascript("window.api.action({type:'play'})");
    bool heardDefault = false, heardCustom = false, heardOff = false;
    for (int iteration = 0; iteration < 260 && !(heardDefault && heardCustom && heardOff); ++iteration) {
        juce::MessageManager::getInstance()->runDispatchLoopUntil(10);
        juce::AudioBuffer<float> audio(2, 512);
        juce::MidiBuffer output;
        processor->processBlock(audio, output);
        for (const auto item : output) {
            auto message = item.getMessage();
            if (message.getNoteNumber() != 43) continue;
            if (message.isNoteOn() && message.getVelocity() == 95) heardDefault = true;
            if (message.isNoteOn() && message.getVelocity() == 64) heardCustom = true;
            if (message.isNoteOff()) heardOff = true;
        }
    }
    assert(heardDefault && heardCustom && heardOff);
    browser->evaluateJavascript("window.api.action({type:'play'})");
    juce::MessageManager::getInstance()->runDispatchLoopUntil(100);
    processor->releaseResources();
    browser->evaluateJavascript(
        "window.api.action({type:'preview',mode:'colors',pressed:true});"
        "window.api.action({type:'select-pattern',t:0,slot:5,page:0});"
        "window.api.action({type:'track-length',t:0,value:9});"
        "window.api.action({type:'color',t:0,value:45})");
    juce::MessageManager::getInstance()->runDispatchLoopUntil(300);
    saved.reset();
    processor->getStateInformation(saved);
    decoded = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(saved.getData()), (int) saved.getSize()));
    restored = lav::projectFromVar(decoded, resolution, resultBpm);
    assert(restored && restored->tracks[0].activePattern == 5 && restored->tracks[0].length == 9);
    assert(restored->tracks[0].color == 45 && restored->tracks[0].patterns[5]->steps[1] == 64);
    browser->evaluateJavascript("window.api.action({type:'preview',mode:'colors',pressed:false})");
    juce::MessageManager::getInstance()->runDispatchLoopUntil(150);
    window.clearContentComponent();
    source->sendMessageNow(juce::MidiMessage::noteOn(1, 57, (juce::uint8) 127));
    source->sendMessageNow(juce::MidiMessage::noteOff(1, 57));
    juce::MessageManager::getInstance()->runDispatchLoopUntil(200);
    saved.reset();
    processor->getStateInformation(saved);
    decoded = juce::JSON::parse(juce::String::fromUTF8(static_cast<const char*>(saved.getData()), (int) saved.getSize()));
    restored = lav::projectFromVar(decoded, resolution, resultBpm);
    assert(restored && restored->tracks[0].patterns[5]->steps[1] == 0);
    processor.reset();
    destination->stop();

    juce::VST3PluginFormat scanner;
    juce::OwnedArray<juce::PluginDescription> descriptions;
    scanner.findAllTypesForFile(descriptions, juce::String::fromUTF8(argv[1]));
    assert(descriptions.size() == 1 && descriptions[0]->name == "LAV Sequencer");
    juce::AudioPluginFormatManager manager;
    manager.addFormat(new juce::VST3PluginFormat());
    juce::String error;
    auto instance = manager.createPluginInstance(*descriptions[0], 48000, 512, error);
    if (!instance) std::fprintf(stderr, "VST3 load error: %s\n", error.toRawUTF8());
    assert(instance && instance->producesMidi());
    juce::MemoryBlock pluginState;
    instance->getStateInformation(pluginState);
    assert(pluginState.getSize() > 0);
    instance->setStateInformation(pluginState.getData(), (int) pluginState.getSize());
    juce::MemoryBlock restoredState;
    instance->getStateInformation(restoredState);
    assert(restoredState.getSize() > 0);
    auto* pluginEditor = instance->createEditorIfNeeded();
    assert(pluginEditor != nullptr);
    delete pluginEditor;
    instance.reset();
    std::puts("Actual VST3 loaded; web editor, state, APC with editor closed and Link-timed MIDI passed");
}
