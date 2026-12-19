# Sequencer v3
npm install
npm start

Settings: select controller input/output and Connect. Enter a virtual output name and Create port. On macOS CoreMIDI creates it; Windows uses the installed teVirtualMIDI SDK DLL via Koffi. Install the vendor driver/SDK first. If DLL discovery fails set VIRTUALMIDI_DLL to the full installed DLL path before launching. Existing loopMIDI output is an optional fallback (Use existing port). No vendor binaries are redistributed. Windows x64/x86 only for SDK adapter; runtime untested. Ableton: enable Track for the created input, select All Channels and Monitor In. Disable APC control surface if it conflicts.

## Tracks and pages

Every page is an 8×8 grid. Tracks can be 1–16, 32, or 64 steps long. A track uses one row per eight steps, rounded up, on the same page. Steps run left to right, then continue on the next row. Pads beyond the end of a track stay disabled. Use **Add page** to open a new empty page and **Add track** to add an 8-step track to the selected page. Track lengths that exceed the space on that page are disabled, as is **Add track** when the page is full. Use the controls beside a track’s first row to set its color, MIDI note (0–127), and loop length. All tracks share the same step rate and loop independently across bar boundaries. For example, 5- and 8-step tracks return to their first steps together every 40 steps. New sessions use 16 steps per 4/4 bar. Select a numbered page or use the arrows to view its tracks.

On APC mini mk2, use the controller’s Session View MIDI ports. The top right button starts or stops playback. Use the left and right arrows below the grid to switch pages. Up and down select a track for the Mute button.

Hold **Note** to show eight pattern slots in the first row of each track. Purple marks the selected pattern, including one queued for the next bar, full track color marks stored patterns, and half brightness marks empty slots. Tap a slot to select it. A new slot copies the playing pattern, including step velocities. During playback the queued pattern starts on the first step of the next bar. Each track keeps its independent step phase, including tracks with nonstandard lengths. With playback stopped, selection is immediate. In the application, click **Note** to open or close the pattern view and click a numbered slot. Hold **Drum** to show the playhead.

Each track starts at MIDI velocity 127. Use its **Vel** button to set the default velocity and reset any per-step overrides. Hold a pad and move fader 1 to set that step’s velocity. The popup shows the value while you hold the pad, and releasing an adjusted pad enables the step with that velocity. The grid displays the number on steps with custom velocity.

**Save** and **Load** use JSON files and preserve the page layout, including empty pages, and all velocity settings. Patterns saved in the older 4×16 and 8×8 layouts keep their notes, steps, colors, tempo, and original steps per bar when loaded. The native engine uses Ableton Link for tempo and transport sync. Use `npm run build:native` after updating the native source, or `npm run dist` to build the app for the current OS.
