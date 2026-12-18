# Sequencer v3
npm install
npm start

Settings: select controller input/output and Connect. Enter a virtual output name and Create port. On macOS CoreMIDI creates it; Windows uses the installed teVirtualMIDI SDK DLL via Koffi. Install the vendor driver/SDK first. If DLL discovery fails set VIRTUALMIDI_DLL to the full installed DLL path before launching. Existing loopMIDI output is an optional fallback (Use existing port). No vendor binaries are redistributed. Windows x64/x86 only for SDK adapter; runtime untested. Ableton: enable Track for the created input, select All Channels and Monitor In. Disable APC control surface if it conflicts.

## Tracks and pages

Every page is an 8×8 grid. Tracks can be 1–16, 32, or 64 steps long. A track uses one row per eight steps, rounded up, on the same page. Steps run left to right, then continue on the next row. Pads beyond the end of a track stay disabled. Use **Add page** to open a new empty page and **Add track** to add an 8-step track to the selected page. Track lengths that exceed the space on that page are disabled, as is **Add track** when the page is full. Use the controls beside a track’s first row to set its color, MIDI note (0–127), and loop length. All tracks share the same step rate and loop independently across bar boundaries. For example, 5- and 8-step tracks return to their first steps together every 40 steps. New sessions use 16 steps per 4/4 bar. Select a numbered page or use the arrows to view its tracks.

On APC mini mk2, use the controller’s Session View MIDI ports. The top right button starts or stops playback. Use these controls directly, without Shift:

- The two rightmost arrow buttons below the pads (◀ and ▶) switch pages.
- Hold **Note** to show the color of every assigned pad on the current page. Release to return to the programmed steps.
- Hold **Drum** to show the current step on each visible track in white. The bottom LEDs show the current column during playback.

The panel in the app has the same arrow and preview controls. Hold Note or Drum on screen for the corresponding preview.

Each track starts at MIDI velocity 127. Use its **Vel** button to set the default velocity and reset any per-step overrides. Hold a pad and move fader 1 to set that step’s velocity. The popup shows the value while you hold the pad, and releasing an adjusted pad enables the step with that velocity. The grid displays the number on steps with custom velocity.

**Save** and **Load** use JSON files and preserve the page layout, including empty pages, and all velocity settings. Patterns saved in the older 4×16 and 8×8 layouts keep their notes, steps, colors, tempo, and original steps per bar when loaded. The native engine uses Ableton Link for tempo and transport sync. Use `npm run build:native` after updating the native source, or `npm run dist` to build the app for the current OS.


On APC mini mk2, the up and down arrows select tracks on the current page. The selection clears after the last track or five seconds of inactivity. Hold Shift and use the left and right arrows to change the selected track's variation. Moving right past the last variation creates an empty one. The track number shows the current variation after a second variation is created. Press Mute while a track is selected to toggle its sound and dim its pads. Variations and mute state are saved in the pattern.
