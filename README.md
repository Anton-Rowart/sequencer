# Sequencer v3
npm install
npm start

Settings: select controller input/output and Connect. Enter a virtual output name and Create port. On macOS CoreMIDI creates it; Windows uses the installed teVirtualMIDI SDK DLL via Koffi. Install the vendor driver/SDK first. If DLL discovery fails set VIRTUALMIDI_DLL to the full installed DLL path before launching. Existing loopMIDI output is an optional fallback (Use existing port). No vendor binaries are redistributed. Windows x64/x86 only for SDK adapter; runtime untested. Ableton: enable Track for the created input, select All Channels and Monitor In. Disable APC control surface if it conflicts.

4×16 and 8×8 both span one 4/4 bar; switching clears the pattern after confirmation. Eight track colors use approximate APC palette swatches; hardware colors and lower LEDs require testing. Save asks for a name then a JSON destination; Load opens a JSON pattern. Tempo, mode, colors and steps are stored. No external clock sync. npm run dist builds on the target OS; not prebuilt.
