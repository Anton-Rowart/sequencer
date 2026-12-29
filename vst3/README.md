# LAV Sequencer VST3

The VST3 uses the standalone sequencer's interface and DAW transport. MIDI notes go to the host. Route APC mini mk2 input to the plugin track in the DAW. Select its MIDI output in Settings for LED feedback; if that output is busy, release it in the DAW.

Projects save their tracks and patterns in the DAW session. The Save and Load buttons use the standalone application's JSON pattern format. The Windows interface requires Microsoft Edge WebView2 Runtime.

## Ableton Live routing

1. On the LAV MIDI track, choose APC as **MIDI From** and set monitoring to **In**. In the plugin settings leave controller input set to **From DAW**.
2. For pad lights, select the APC output in plugin settings. If the output cannot be opened, disable that output in Live's MIDI settings and reconnect it in LAV. The MIDI input must stay enabled in Live.
3. Put the instrument on another MIDI track. Choose the LAV track and then LAV Sequencer in **MIDI From**, and set monitoring to **In**. Arm this track when recording.
4. Start, stop, set tempo and seek in Live. The sequencer follows the DAW's position, assuming 4/4 bars for pattern switches.

The plugin consumes incoming MIDI instead of forwarding controller messages. If direct controller input is selected as a fallback, host input is ignored to avoid duplicate commands. A physical controller and Live are needed to verify this routing on the target system.

## Velocity fader in FL Studio

Hold a pad and move the first APC fader. The plugin accepts CC 48 on any MIDI channel. If FL Studio does not pass this CC to the VST3, link the exposed **Step Velocity Fader** parameter to the first APC fader: open the plugin wrapper's **Browse parameters**, find the parameter, choose **Link to controller**, and move the fader. The parameter only changes a pad while that pad is held. If the APC is opened directly as the plugin's controller input, direct CC input remains available.

## Build

Install CMake 3.22 or newer and use JUCE 8.0.9. Then run:

```sh
cmake -S vst3 -B build-vst3 -DJUCE_DIR=/path/to/JUCE -DCMAKE_BUILD_TYPE=Release
cmake --build build-vst3 --config Release --target LavSequencer_VST3
```

On Windows, install the Microsoft.Web.WebView2 NuGet package and provide its parent directory through `JUCE_WEBVIEW2_PACKAGE_LOCATION`. The GitHub Actions workflow builds the Windows x64 plugin and runs the platform-independent model and pattern tests.

JUCE is licensed under AGPLv3 or a commercial licence. Review the relevant licence terms before distributing a build.
