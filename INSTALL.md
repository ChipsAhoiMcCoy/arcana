# Installing Arcana

Install the full Steam version of Persona 3 Reload on Windows 10 or 11 first. Arcana adds its own files beside the game and leaves the game's files and saves alone.

## Install

1. Open the [latest Arcana release](https://github.com/ChipsAhoiMcCoy/arcana/releases/latest). Under **Assets**, choose `arcana-<version>.zip`. Skip the checksum file ending in `.sha256` and the source code archives.
2. Extract the zip. Look for `dsound.dll`, the `Arcana` folder, `README.txt` and `INSTALL.txt`.
3. In your Steam library, open Persona 3 Reload's **Properties**, then **Installed Files**, then **Browse**. Open `P3R`, then `Binaries`, then `Win64`. This folder contains `P3R.exe`. The default location is:

   `C:\Program Files (x86)\Steam\steamapps\common\P3R\P3R\Binaries\Win64`

4. Copy `dsound.dll` and the entire `Arcana` folder next to `P3R.exe`. Check for these two paths:

   - `Win64\dsound.dll`
   - `Win64\Arcana\arcana.dll`

5. Start your screen reader, then launch the game from Steam. Listen for “Arcana loaded”. If you don't use a screen reader, Arcana uses Windows speech.

## First launch

Press Space or A at each notice. If you hear a title screen description, press Enter, Space or A to finish it. Press again at “Press any button” to open the title menu.

Press F1 or hold both triggers and press Menu to browse the controls for the current screen. Release the triggers and use Up and Down or the D-pad to move. Enter or A repeats a control. Escape or B returns to the game.

Arcana follows your game's text language by default. To change it, press F2 or hold both triggers and press View. Use Tab or RB to reach Language. This changes Arcana's speech and descriptions while leaving the game's language alone.

## Update

If you have Arcana 0.8.0 or newer, you can update in the game.

1. Press F2 or hold both triggers and press View. Use Tab or RB to reach Updates.
2. If the first row offers to check for updates, press Enter or controller A. Once a version is available, you can move down one row and press Enter or A to hear what's new.
3. On the first row, press Enter or A to download the available version. You can keep playing. Return to that row to check progress.
4. Once Arcana says the download is ready, restart the game to install it.

To update by hand, quit the game and copy the new `dsound.dll` and `Arcana` folder over the old ones. Your settings are kept separately.

Coming from a version named Persona 3 Access (0.2.0 or older)? Delete the old `Win64\P3RAccess` folder; the new `Arcana` folder replaces it. Your settings move over by themselves the first time the game starts.

## Uninstall

Close the game. Remove `Win64\dsound.dll` and `Win64\Arcana`. To also remove settings and logs, delete `%LOCALAPPDATA%\Arcana` (press Windows+R, paste that path, press Enter). Your saves are untouched.

## Troubleshooting

### No speech at all, and no "Arcana loaded"

- Check the two paths above. The usual mistake is `dsound.dll` in the wrong folder (the top `P3R` folder, or an extra folder left from extracting).
- Check for `%LOCALAPPDATA%\Arcana\arcana.log`. If it was not created or updated when you started the game, the mod did not load.
- Antivirus can quarantine `dsound.dll` or `arcana.dll`, because the mod loads itself into the game. Check your antivirus's history; only you can decide whether to allow them. You can also build the mod yourself from source.
- Move `dsound.dll` out and check the game runs without the mod. If it doesn't, the problem is elsewhere.

### Windows speech instead of your screen reader

- Start your screen reader before the game. The mod picks its speech at startup and does not switch later.
- Run your screen reader and the game at the same permission level: if only one runs as administrator, they may not be able to talk.
- The log line starting `speech: using backend` says what was chosen. Other `speech:` lines saying something failed, or hearing "Arcana loaded, no speech backend", mean no speech could start: please report it.

### Arcana warns about the game version or cannot find the engine

If Arcana doesn't recognize the game version, it disables menu reading. Messages and some exploration features may still work. If Arcana says it could not find the game engine, it stops loading.

Check that you have the full Steam game and the [latest Arcana release](https://github.com/ChipsAhoiMcCoy/arcana/releases/latest). If the problem continues, please [report it](https://github.com/ChipsAhoiMcCoy/arcana/issues) with the log and mention whether it started after a game update.

### Speech works, but no wall tones, sonar or narrator

- Press F2 (both triggers and View on a controller), then open Volume. Check Master and the volume for the sound you are missing. Under Output device, choose Windows default or the device you are listening to. If you just reconnected it, reopen F2 to refresh the list. Your screen reader and game audio have their own outputs.
- To check a cue, open **Sound test** in F2. Move to a sound and press Enter or A. If it plays here but you don't hear it in the field, check the settings below while you're free to explore.
- **Sonar** switches between On and Off with F3 or both triggers and R3. If you hear only one destination or one category, check **Plays** under Sonar. Choose “everything nearby” and check **Range**. You can still use the right stick and hear route pings with sonar off.
- If one sonar sound is missing, check its switch under **Sonar** and its level under **Sonar volumes**. The Exits switch covers doors and stairs, but stairs have their own volume. A level of zero also silences that sound in Sound test.
- For missing route pings, check **Shadow sounds** under Volume. For wall tones, check **Wall tones** under Exploring. By default they play only while moving near a wall.
- For movie descriptions, check **Movies** under Audio description. The recorded narrator speaks English. Other languages and extended descriptions use your screen reader.
- Check these exist:
  - `Win64\Arcana\assets\audio\walltones\2\north.wav`
  - `Win64\Arcana\assets\audio\sonar`
  - `Win64\Arcana\assets\ad`
  - `Win64\Arcana\assets\audio\review_straight.wav`, `review_path.wav` and `review_unreachable.wav` for route pings

### The game crashes

The crash is recorded in the log. Please report it. The crashed session's log is `arcana.log` until you start the game again, then `arcana.last-play.log`.

## Finding the log

The log is `%LOCALAPPDATA%\Arcana\arcana.log` (press Windows+R, paste `%LOCALAPPDATA%\Arcana`, press Enter). Settings are in the same folder, in `settings.ini`, and keys you changed in `keys.ini`. The log holds what the mod spoke, including story text, and may show your Windows user name in a path, so look it over before sharing it.
