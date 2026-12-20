#pragma once
#include "SequencerModel.h"
#include <juce_core/juce_core.h>
#include <cmath>

namespace lav {
inline juce::var patternToVar(const Pattern& pattern, int length, bool velocities) {
    juce::Array<juce::var> result;
    for (int i = 0; i < length; ++i) {
        auto value = pattern.steps[static_cast<std::size_t>(i)];
        result.add(velocities ? (value > 0 && value < 128 ? juce::var(static_cast<int>(value)) : juce::var())
                              : juce::var(value != 0));
    }
    return result;
}

inline juce::var projectToVar(const Project& project, int stepsPerBar, double bpm) {
    auto root = std::make_unique<juce::DynamicObject>();
    root->setProperty("version", 5);
    root->setProperty("name", "LAV pattern");
    root->setProperty("bpm", bpm);
    root->setProperty("stepsPerBar", stepsPerBar);
    root->setProperty("currentPage", project.currentPage);
    juce::Array<juce::var> pages;
    for (int page = 0; page < project.pageCount; ++page) {
        juce::Array<juce::var> tracks;
        for (const auto& track : project.tracks) {
            if (track.page != page) continue;
            const int active = track.playback->active.load();
            if (active < 0 || active >= patternCount || !track.patterns[static_cast<std::size_t>(active)]) continue;
            auto item = std::make_unique<juce::DynamicObject>();
            item->setProperty("note", track.note);
            item->setProperty("color", track.color);
            item->setProperty("velocity", track.velocity);
            item->setProperty("muted", track.muted);
            item->setProperty("variantIndex", active);
            item->setProperty("steps", patternToVar(*track.patterns[static_cast<std::size_t>(active)], track.length, false));
            item->setProperty("stepVelocities", patternToVar(*track.patterns[static_cast<std::size_t>(active)], track.length, true));
            juce::Array<juce::var> variants;
            for (const auto& pattern : track.patterns) {
                if (!pattern) { variants.add({}); continue; }
                auto variant = std::make_unique<juce::DynamicObject>();
                variant->setProperty("steps", patternToVar(*pattern, track.length, false));
                variant->setProperty("stepVelocities", patternToVar(*pattern, track.length, true));
                variants.add(juce::var(variant.release()));
            }
            while (variants.size() > 1 && variants.getLast().isVoid()) variants.removeLast();
            item->setProperty("variants", variants);
            tracks.add(juce::var(item.release()));
        }
        pages.add(juce::var(tracks));
    }
    root->setProperty("pages", pages);
    return juce::var(root.release());
}

inline bool patternFromVar(const juce::var& source, int length, Pattern& out) {
    auto* steps = source.getProperty("steps", {}).getArray();
    auto* velocities = source.getProperty("stepVelocities", {}).getArray();
    if (!steps || steps->size() != length || (velocities && velocities->size() != length)) return false;
    for (int step = 0; step < length; ++step) {
        const auto& on = steps->getReference(step);
        if (!on.isBool()) return false;
        if (!static_cast<bool>(on)) continue;
        int velocity = 128;
        if (velocities) {
            const auto& value = velocities->getReference(step);
            if (!value.isVoid() && !value.isUndefined()) {
                if (!value.isInt() || static_cast<int>(value) < 1 || static_cast<int>(value) > 127) return false;
                velocity = static_cast<int>(value);
            }
        }
        out.steps[static_cast<std::size_t>(step)] = static_cast<uint8_t>(velocity);
    }
    return true;
}

inline std::optional<Project> projectFromVar(const juce::var& root, int& resolution, double& bpm) {
    if (!root.isObject()) return {};
    int version = static_cast<int>(root.getProperty("version", 1));
    bpm = static_cast<double>(root.getProperty("bpm", 0));
    if (!std::isfinite(bpm) || bpm < 30 || bpm > 300) return {};
    Project result;
    result.tracks.clear();

    auto add = [&](const juce::var& source, int page, int defaultNote, int defaultColor) -> bool {
        if (!source.isObject()) return false;
        auto* steps = source.getProperty("steps", {}).getArray();
        if (!steps) return false;
        Track track;
        if (!track.setLength(steps->size())) return false;
        track.page = page;
        track.note = static_cast<int>(source.getProperty("note", defaultNote));
        track.color = static_cast<int>(source.getProperty("color", defaultColor));
        track.velocity = static_cast<int>(source.getProperty("velocity", 127));
        track.muted = static_cast<bool>(source.getProperty("muted", false));
        if (track.note < 0 || track.note > 127 || track.velocity < 1 || track.velocity > 127) return false;
        if (!(track.color == 5 || track.color == 9 || track.color == 13 || track.color == 21 ||
              track.color == 37 || track.color == 45 || track.color == 53 || track.color == 57)) return false;
        track.patterns.fill({});
        auto* variants = source.getProperty("variants", {}).getArray();
        int active = static_cast<int>(source.getProperty("variantIndex", 0));
        if (version >= 5) {
            if (!variants || variants->isEmpty() || variants->size() > patternCount ||
                active < 0 || active >= variants->size()) return false;
            for (int slot = 0; slot < variants->size(); ++slot) {
                const auto& item = variants->getReference(slot);
                if (item.isVoid() || item.isUndefined()) continue;
                Pattern pattern;
                if (!patternFromVar(item, track.length, pattern)) return false;
                track.patterns[static_cast<std::size_t>(slot)] = pattern;
            }
        } else {
            Pattern pattern;
            if (!patternFromVar(source, track.length, pattern)) return false;
            track.patterns[0] = pattern;
            active = 0;
        }
        if (!track.patterns[static_cast<std::size_t>(active)]) return false;
        track.activePattern = active;
        track.playback->active.store(active);
        if (result.usedRows(page) + (track.length + 7) / 8 > 8) return false;
        result.tracks.push_back(std::move(track));
        return true;
    };

    if (version >= 3 && version <= 5) {
        resolution = static_cast<int>(root.getProperty("stepsPerBar", 0));
        auto* pages = root.getProperty("pages", {}).getArray();
        if (!pages || pages->isEmpty()) return {};
        result.pageCount = pages->size();
        result.currentPage = juce::jlimit(0, result.pageCount - 1, static_cast<int>(root.getProperty("currentPage", 0)));
        for (int page = 0; page < pages->size(); ++page) {
            auto* group = pages->getReference(page).getArray();
            if (!group) return {};
            for (const auto& track : *group) if (!add(track, page, 36, 5)) return {};
        }
    } else if (version == 2) {
        resolution = static_cast<int>(root.getProperty("stepsPerBar", 0));
        auto* tracks = root.getProperty("tracks", {}).getArray();
        if (!tracks) return {};
        int page = 0;
        for (const auto& track : *tracks) {
            auto* steps = track.getProperty("steps", {}).getArray();
            if (!steps) return {};
            if (result.usedRows(page) + (steps->size() + 7) / 8 > 8) ++page;
            result.pageCount = page + 1;
            if (!add(track, page, 36, 5)) return {};
        }
    } else if (version == 1) {
        const int mode = static_cast<int>(root.getProperty("mode", 0));
        auto* steps = root.getProperty("steps", {}).getArray();
        auto* colors = root.getProperty("colors", {}).getArray();
        if ((mode != 4 && mode != 8) || !steps || steps->size() != mode || !colors || colors->size() != 8) return {};
        resolution = 64 / mode;
        const int notes[] = {36, 38, 42, 46, 39, 45, 37, 56};
        for (int t = 0; t < mode; ++t) {
            auto item = std::make_unique<juce::DynamicObject>();
            item->setProperty("steps", steps->getReference(t));
            if (!add(juce::var(item.release()), 0, notes[t], static_cast<int>(colors->getReference(t)))) return {};
        }
    } else return {};
    if (resolution != 8 && resolution != 16) return {};
    return result;
}
}
