# LAV Sequencer VST3 prototype

This is an early prototype for testing the VST3 host connection. It contains an 8-by-8 step grid with fixed drum notes and velocity 127. It follows the host transport and tempo, sends MIDI notes to the host, and saves the grid in the host project.

The prototype does not yet include APC mini control or LED feedback, the standalone application's track and pattern features, import/export of its JSON files, or Windows build verification.

## Build

Use CMake 3.22 or newer, JUCE 8.0.9 and a C++17 compiler. For example, with JUCE checked out alongside this project:

```sh
cmake -S vst3 -B build-vst3 -DJUCE_DIR=/path/to/JUCE -DCMAKE_BUILD_TYPE=Release
cmake --build build-vst3 --config Release --target LavSequencer_VST3
```

JUCE is licensed under AGPLv3 or a commercial licence. Review its licence before distributing a build.

To check host timing and state serialization:

```sh
cmake --build build-vst3 --config Release --target LavSmoke
```

Run the resulting LavSmoke executable from its build directory.
