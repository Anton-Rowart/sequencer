# LAV Sequencer VST3

The VST3 uses the standalone sequencer's interface and DAW transport. MIDI notes go to the host. Route APC mini mk2 input to the plugin track in the DAW. Select its MIDI output in Settings for LED feedback; if that output is busy, release it in the DAW.

Projects save their tracks and patterns in the DAW session. The Save and Load buttons use the standalone application's JSON pattern format. The Windows interface requires Microsoft Edge WebView2 Runtime.

## Ableton Live routing

1. On the LAV MIDI track, choose APC as **MIDI From** and set monitoring to **In**. In the plugin settings leave controller input set to **From DAW**.
2. For pad lights, select the APC output in plugin settings. If the output cannot be opened, disable that output in Live's MIDI settings and reconnect it in LAV. The MIDI input must stay enabled in Live.
3. Put the instrument on another MIDI track. Choose the LAV track and then LAV Sequencer in **MIDI From**, and set monitoring to **In**. Arm this track when recording.
4. Start, stop, set tempo and seek in Live. The sequencer follows the DAW's position, assuming 4/4 bars for pattern switches.

The plugin consumes incoming MIDI instead of forwarding controller messages. If direct controller input is selected as a fallback, host input is ignored to avoid duplicate commands. A physical controller and Live are needed to verify this routing on the target system.

## Experimental DAW pad-light bridge

This prototype uses two instances of this plugin in the same host process. It is intended to test pad lighting without directly opening the APC output. It has not been tested with Ableton Live or physical APC hardware.

1. On the main LAV instance, leave the experimental bridge option unchecked. Route APC input to the main instance as described above, and keep your existing instrument MIDI route. Set controller output to None.
2. Create a second MIDI track, load a second LAV instance, open Settings and enable **Experimental: this instance sends pad lights to DAW**. This instance emits pad-light events instead of sequencer notes; leave it monitored/active even when the transport is stopped.
3. On a third MIDI track, set **MIDI From** to the second LAV track and select the LAV plugin as the lower source. Set Monitor to In, set MIDI To to the APC's first output, and select channel 7. Keep this path separate from the instrument track. Enable the APC output's Track setting in Live.

Limitations: only the 8x8 pads are sent; the side and bottom button LEDs are not yet supported. Dim colors are approximated with the APC's dark palette because Live can collapse MIDI channels. VST/Live may convert zero-velocity Note On into Note Off, so switching lights off may not work on the real controller. Live may pause processing while stopped; plugin sandboxing in separate processes prevents the two instances sharing state. The bridge supports a single main LAV instance per host process and is experimental, not a replacement for hardware testing.

## Build

Install CMake 3.22 or newer and use JUCE 8.0.9. Then run:

```sh
cmake -S vst3 -B build-vst3 -DJUCE_DIR=/path/to/JUCE -DCMAKE_BUILD_TYPE=Release
cmake --build build-vst3 --config Release --target LavSequencer_VST3
```

On Windows, install the Microsoft.Web.WebView2 NuGet package and provide its parent directory through `JUCE_WEBVIEW2_PACKAGE_LOCATION`. The GitHub Actions workflow builds the Windows x64 plugin and runs the platform-independent model and pattern tests.

JUCE is licensed under AGPLv3 or a commercial licence. Review the relevant licence terms before distributing a build.
