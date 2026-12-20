#pragma once

#if JUCE_WINDOWS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>

// JUCE's WinMM backend does not expose the MMRESULT that caused openDevice
// to fail. Probe the same uniquely named port separately; report this as a
// second attempt because the port can change state between calls.
inline juce::String diagnoseWindowsMidiOutput(const juce::String& selectedName) {
    UINT selectedId = 0;
    int matches = 0;
    for (UINT id = 0; id < midiOutGetNumDevs(); ++id) {
        MIDIOUTCAPSW caps{};
        if (midiOutGetDevCapsW(id, &caps, sizeof(caps)) == MMSYSERR_NOERROR &&
            selectedName == juce::String(caps.szPname)) {
            selectedId = id;
            ++matches;
        }
    }
    if (matches != 1)
        return "Windows diagnostic unavailable: the port name is missing or ambiguous. Refresh the device list.";
    HMIDIOUT handle = nullptr;
    const auto result = midiOutOpen(&handle, selectedId, 0, 0, CALLBACK_NULL);
    if (result == MMSYSERR_NOERROR) {
        midiOutClose(handle);
        return "Windows diagnostic: a separate probe opened the port. Its availability may have changed; press Connect again.";
    }
    wchar_t description[MAXERRORLENGTH]{};
    const auto hasDescription = midiOutGetErrorTextW(result, description, MAXERRORLENGTH) == MMSYSERR_NOERROR;
    const auto detail = hasDescription ? juce::String(description) : juce::String("Unknown Windows MIDI error");
    juce::String hint;
    if (result == MMSYSERR_ALLOCATED)
        hint = " The output is already allocated; another app, Live or another plugin instance may be using it.";
    else if (result == MMSYSERR_BADDEVICEID || result == MMSYSERR_NODRIVER || result == MMSYSERR_NOTENABLED)
        hint = " Reconnect the controller, then refresh the MIDI list.";
    return "Windows diagnostic (separate probe): " + detail + " (MMRESULT " + juce::String((int) result) + ")." + hint;
}
#endif
