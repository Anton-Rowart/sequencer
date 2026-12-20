# LAV Sequencer VST3

The VST3 uses the standalone sequencer's interface and Ableton Link transport. MIDI notes go to the host. APC mini mk2 input and output can be selected in Settings.

Projects save their tracks and patterns in the DAW session. The Save and Load buttons use the standalone application's JSON pattern format. The Windows interface requires Microsoft Edge WebView2 Runtime.

## Build

Install CMake 3.22 or newer and use JUCE 8.0.9. Initialise the repository submodules recursively to obtain Ableton Link and Asio, then run:

```sh
cmake -S vst3 -B build-vst3 -DJUCE_DIR=/path/to/JUCE -DCMAKE_BUILD_TYPE=Release
cmake --build build-vst3 --config Release --target LavSequencer_VST3
```

On Windows, install the Microsoft.Web.WebView2 NuGet package and provide its parent directory through `JUCE_WEBVIEW2_PACKAGE_LOCATION`. The GitHub Actions workflow builds the Windows x64 plugin and runs the platform-independent model and pattern tests.

JUCE is licensed under AGPLv3 or a commercial licence. Ableton Link is licensed under GPLv2-or-later or a proprietary licence. Review the relevant licence terms before distributing a build.
