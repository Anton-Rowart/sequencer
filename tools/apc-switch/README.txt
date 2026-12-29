LAV APC mini mk2 Switch (Windows)

1. Close Ableton Live completely.
2. Run LAV-APC-Switch.cmd. If access to the Ableton installation is denied,
   right-click the CMD file and choose Run as administrator.
3. Choose the Live installation, then choose:
   - Режим LAV: temporarily moves the stock APC mini mk2 script out of
     MIDI Remote Scripts, making the original port available for LAV.
   - Вернуть Ableton: restores the original script and normal integration.
4. Launch Ableton Live. Switching will not take effect in an already running Live.

The tool does not download or recreate scripts. If the original script was
previously deleted without a backup, first restore it from your Ableton Live
installation or your original backup. If Live is installed outside its default
location, select its Resources/MIDI Remote Scripts folder with the browse button.
If Live is updated, the new version may include its own copy of the stock script;
select that version and set the mode again. Only APC_mini_mk2 is moved.
