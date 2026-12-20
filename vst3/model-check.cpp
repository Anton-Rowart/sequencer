#undef NDEBUG
#include "SequencerModel.h"
#include <cassert>
#include <iostream>

int main() {
    lav::Project project;
    assert(project.addTrack(0));
    assert(project.resizeTrack(0, 5));
    auto& track = project.tracks[0];
    track.patterns[0]->steps[0] = 100;
    track.patterns[0]->steps[2] = 80;
    assert(track.selectPattern(6, true));
    assert(track.queuedPattern == 6 && track.activePattern == 0);
    assert(track.patterns[6]->steps[0] == 100);
    track.patterns[6]->steps[1] = 60;
    assert(track.velocityAt(16) == 0);
    track.onBar();
    assert(track.velocityAt(16) == 60);
    assert(track.velocityAt(20) == 100);
    track.muted = true;
    assert(track.velocityAt(20) == 0);
    assert(project.addTrack(0));
    assert(project.resizeTrack(1, 64) == false);
    assert(project.resizeTrack(0, 8));
    assert(project.resizeTrack(1, 32));
    lav::Controller controller(project);
    controller.select(1, 100);
    assert(controller.selected == 0);
    assert(controller.padLed(0, 7, false, false, -1).color == project.tracks[0].color);
    controller.mute(200);
    assert(!project.tracks[0].muted);
    controller.tick(5200);
    assert(controller.selected == -1);
    assert(controller.pressPad(0, 4, true, false));
    assert(project.tracks[0].activePattern == 4);
    assert(controller.padLed(0, 4, true, false, 0).color == 49);
    assert(controller.padLed(0, 7, true, false, 0).brightness == 50);
    lav::Project rhythmic;
    assert(rhythmic.addTrack(0) && rhythmic.resizeTrack(0, 5));
    assert(rhythmic.addTrack(0) && rhythmic.resizeTrack(1, 7));
    auto& five = rhythmic.tracks[0];
    auto& seven = rhythmic.tracks[1];
    five.note = 60;
    seven.note = 61;
    five.patterns[0]->steps[0] = 80;
    seven.patterns[0]->steps[0] = 70;
    five.patterns[3] = *five.patterns[0];
    seven.patterns[4] = *seven.patterns[0];
    five.patterns[3]->steps[1] = 90;
    seven.patterns[4]->steps[2] = 60;
    lav::Scheduler scheduler;
    std::vector<std::array<int, 3>> events;
    auto emit = [&](int note, int velocity, int sample) { events.push_back({note, velocity, sample}); };
    scheduler.process(rhythmic, 0, 60, 4, 16, 16, 0, emit);
    assert(scheduler.currentStep == 15);
    five.playback->queued.store(3);
    seven.playback->queued.store(4);
    scheduler.process(rhythmic, 4.0, 60, 4, 1, 16, 0, emit);
    assert(scheduler.currentStep == 16);
    assert(five.playback->active.load() == 3 && seven.playback->active.load() == 4);
    assert(events.back()[0] == 61 && events.back()[1] == 60);
    assert(events[events.size() - 2][0] == 60 && events[events.size() - 2][1] == 90);
    scheduler.stop(emit);
    assert(scheduler.currentStep == -1);
    std::cout << "Pattern copying, bar switching, polymetric phase and page capacity passed\n";
}
