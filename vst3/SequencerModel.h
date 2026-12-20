#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <memory>
#include <cstdint>
#include <cmath>
#include <optional>
#include <utility>
#include <vector>

namespace lav {
constexpr int gridSize = 8;
constexpr int maxSteps = 64;
constexpr int patternCount = 8;

struct Pattern {
    std::array<uint8_t, maxSteps> steps{};
};

struct TrackPlayback {
    std::atomic<int> active{0};
    std::atomic<int> queued{-1};
};

struct Track {
    int page = 0;
    int length = 8;
    int note = 36;
    int color = 5;
    int velocity = 127;
    bool muted = false;
    int activePattern = 0;
    int queuedPattern = -1;
    std::shared_ptr<TrackPlayback> playback = std::make_shared<TrackPlayback>();
    std::array<std::optional<Pattern>, patternCount> patterns;

    Track() { patterns[0] = Pattern{}; }

    bool setLength(int value) {
        if (!((value >= 1 && value <= 16) || value == 32 || value == 64)) return false;
        if (value < length) {
            for (auto& pattern : patterns) {
                if (pattern)
                    std::fill(pattern->steps.begin() + value, pattern->steps.end(), 0);
            }
        }
        length = value;
        return true;
    }

    bool selectPattern(int slot, bool playing) {
        if (slot < 0 || slot >= patternCount || !patterns[activePattern]) return false;
        if (slot == activePattern) {
            queuedPattern = -1;
            return true;
        }
        if (!patterns[slot]) patterns[slot] = *patterns[activePattern];
        if (playing) queuedPattern = slot;
        else {
            activePattern = slot;
            queuedPattern = -1;
        }
        return true;
    }

    void onBar() {
        if (queuedPattern < 0) return;
        activePattern = queuedPattern;
        queuedPattern = -1;
    }

    int velocityAt(std::int64_t step) const {
        if (muted || step < 0 || !patterns[activePattern]) return 0;
        const auto value = patterns[activePattern]->steps[static_cast<std::size_t>(step % length)];
        return value == 128 ? velocity : value;
    }
};

struct Project {
    int pageCount = 1;
    int currentPage = 0;
    std::vector<Track> tracks;

    int usedRows(int page) const {
        int result = 0;
        for (const auto& track : tracks)
            if (track.page == page) result += (track.length + gridSize - 1) / gridSize;
        return result;
    }

    bool addTrack(int page) {
        if (page < 0 || page >= pageCount || usedRows(page) >= gridSize) return false;
        Track track;
        track.page = page;
        auto next = std::find_if(tracks.begin(), tracks.end(),
                                 [page](const Track& existing) { return existing.page > page; });
        tracks.insert(next, track);
        return true;
    }

    bool resizeTrack(std::size_t index, int value) {
        if (index >= tracks.size()) return false;
        auto& track = tracks[index];
        const int nextRows = (value + gridSize - 1) / gridSize;
        const int currentRows = (track.length + gridSize - 1) / gridSize;
        if (usedRows(track.page) + nextRows - currentRows > gridSize) return false;
        return track.setLength(value);
    }
};
class Scheduler {
public:
    template <typename Emit>
    void stop(Emit&& emit) {
        for (int note = 0; note < 128; ++note)
            if (sounding[static_cast<std::size_t>(note)]) emit(note, 0, 0);
        sounding.fill(false);
        initialised = false;
        currentStep = -1;
    }

    template <typename Emit>
    void process(const Project& project, double beat, double bpm, double sampleRate,
                 int sampleCount, int resolution, double startBeat, Emit&& emit) {
        if (bpm <= 0 || sampleRate <= 0 || sampleCount <= 0) return;
        if (!initialised)
            firstBarStep = static_cast<std::int64_t>(std::floor(startBeat / 4.0 + 1.0e-6)) * resolution;
        const double quartersPerSample = bpm / (60.0 * sampleRate);
        for (int sample = 0; sample < sampleCount; ++sample) {
            auto absolute = static_cast<std::int64_t>(std::floor((beat + sample * quartersPerSample) * (resolution / 4.0)));
            if (initialised && absolute == lastStep) continue;
            auto step = std::max<std::int64_t>(0, absolute - firstBarStep);
            for (int note = 0; note < 128; ++note)
                if (sounding[static_cast<std::size_t>(note)]) emit(note, 0, sample);
            sounding.fill(false);
            std::array<uint8_t, 128> velocities{};
            for (const auto& track : project.tracks) {
                if (step % resolution == 0) {
                    auto queued = track.playback->queued.load();
                    if (queued >= 0 && queued < patternCount && track.patterns[static_cast<std::size_t>(queued)]) {
                        const int next = queued;
                        if (track.playback->queued.compare_exchange_strong(queued, -1))
                            track.playback->active.store(next);
                    }
                }
                const int active = track.playback->active.load();
                if (track.muted || active < 0 || active >= patternCount || !track.patterns[static_cast<std::size_t>(active)]) continue;
                auto value = track.patterns[static_cast<std::size_t>(active)]->steps[static_cast<std::size_t>(step % track.length)];
                auto velocity = static_cast<uint8_t>(value == 128 ? track.velocity : value);
                velocities[static_cast<std::size_t>(track.note)] = std::max(velocities[static_cast<std::size_t>(track.note)], velocity);
            }
            for (int note = 0; note < 128; ++note) {
                auto velocity = velocities[static_cast<std::size_t>(note)];
                if (velocity) {
                    emit(note, velocity, sample);
                    sounding[static_cast<std::size_t>(note)] = true;
                }
            }
            currentStep = step;
            lastStep = absolute;
            initialised = true;
        }
    }

    std::int64_t currentStep = -1;
private:
    std::array<bool, 128> sounding{};
    std::int64_t lastStep = -1;
    std::int64_t firstBarStep = 0;
    bool initialised = false;
};

struct PadLed {
    int color = 0;
    int brightness = 100;
};

class Controller {
public:
    explicit Controller(Project& value) : project(value) {}

    void select(int direction, std::int64_t nowMs) {
        std::vector<std::size_t> indices;
        for (std::size_t i = 0; i < project.tracks.size(); ++i)
            if (project.tracks[i].page == project.currentPage) indices.push_back(i);
        if (indices.empty()) { selected = -1; return; }
        auto position = std::find(indices.begin(), indices.end(), static_cast<std::size_t>(selected));
        int next = position == indices.end() ? (direction > 0 ? 0 : static_cast<int>(indices.size()) - 1)
                                             : static_cast<int>(position - indices.begin()) + direction;
        selected = next >= 0 && next < static_cast<int>(indices.size()) ? static_cast<int>(indices[next]) : -1;
        selectionTime = nowMs;
    }

    void tick(std::int64_t nowMs) {
        if (selected >= 0 && nowMs - selectionTime >= 5000) selected = -1;
    }

    void navigate(int direction) {
        int next = project.currentPage + direction;
        if (next >= 0 && next < project.pageCount) {
            project.currentPage = next;
            selected = -1;
        }
    }

    void mute(std::int64_t nowMs) {
        if (selected < 0 || selected >= static_cast<int>(project.tracks.size())) return;
        auto& track = project.tracks[static_cast<std::size_t>(selected)];
        track.muted = !track.muted;
        selectionTime = nowMs;
    }

    std::optional<std::pair<std::size_t, int>> laneAt(int row) const {
        if (row < 0 || row >= gridSize) return {};
        int position = 0;
        for (std::size_t index = 0; index < project.tracks.size(); ++index) {
            const auto& track = project.tracks[index];
            if (track.page != project.currentPage) continue;
            int rows = (track.length + gridSize - 1) / gridSize;
            if (row >= position && row < position + rows) return std::make_pair(index, (row - position) * gridSize);
            position += rows;
        }
        return {};
    }

    bool pressPad(int row, int column, bool noteMode, bool playing) {
        if (column < 0 || column >= gridSize) return false;
        auto lane = laneAt(row);
        if (!lane) return false;
        auto& track = project.tracks[lane->first];
        if (noteMode) return lane->second == 0 && track.selectPattern(column, playing);
        const auto step = lane->second + column;
        if (step >= track.length || !track.patterns[track.activePattern]) return false;
        auto& velocity = track.patterns[track.activePattern]->steps[static_cast<std::size_t>(step)];
        velocity = velocity ? 0 : 128;
        return true;
    }

    PadLed padLed(int row, int column, bool noteMode, bool drumMode, std::int64_t step) const {
        auto lane = laneAt(row);
        if (!lane || column < 0 || column >= gridSize) return {};
        const auto& track = project.tracks[lane->first];
        PadLed result{0, track.muted ? 50 : 100};
        if (noteMode) {
            if (lane->second) return {track.color, 50};
            const int selectedSlot = track.queuedPattern >= 0 ? track.queuedPattern : track.activePattern;
            if (column == selectedSlot) result.color = 49;
            else {
                result.color = track.color;
                if (!track.patterns[static_cast<std::size_t>(column)]) result.brightness = 50;
            }
            return result;
        }
        const int padStep = lane->second + column;
        if (padStep >= track.length) return {};
        if (drumMode && step >= 0 && step % track.length == padStep) result.color = 3;
        else if (selected == static_cast<int>(lane->first) || (track.patterns[track.activePattern] &&
                 track.patterns[track.activePattern]->steps[static_cast<std::size_t>(padStep)]))
            result.color = track.color;
        return result;
    }

    int selected = -1;
private:
    Project& project;
    std::int64_t selectionTime = 0;
};

}
