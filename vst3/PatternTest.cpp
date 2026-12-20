#undef NDEBUG
#include "PatternIO.h"
#include <cassert>
#include <cstdio>

int main() {
    lav::Project project;
    assert(project.addTrack(0));
    auto& track = project.tracks[0];
    assert(track.setLength(7));
    track.note = 43;
    track.velocity = 95;
    track.patterns[0]->steps[0] = 128;
    track.patterns[0]->steps[2] = 67;
    assert(track.selectPattern(3, false));
    track.playback->active.store(3);
    track.patterns[3]->steps[1] = 44;
    track.muted = true;
    auto json = juce::JSON::toString(lav::projectToVar(project, 16, 132));
    int resolution = 0;
    double bpm = 0;
    auto result = lav::projectFromVar(juce::JSON::parse(json), resolution, bpm);
    assert(result && resolution == 16 && bpm == 132);
    assert(result->tracks.size() == 1);
    const auto& restored = result->tracks[0];
    assert(restored.length == 7 && restored.note == 43 && restored.velocity == 95 && restored.muted);
    assert(restored.activePattern == 3 && restored.patterns[3] && !restored.patterns[2]);
    assert(restored.patterns[3]->steps[0] == 128 && restored.patterns[3]->steps[1] == 44);
    assert(restored.patterns[0]->steps[2] == 67);
    std::puts("v5 pattern JSON round-trip passed");
}
