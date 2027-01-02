# Arcana

Arcana is a screen-reader accessibility mod for Persona 3 Reload on Steam. It speaks the game through your screen reader and adds sound for getting around: wall tones, a sonar of the people, doors, exits and things around you, and an auto-walk to any place of interest.

This is an unofficial fan project, not affiliated with or endorsed by Atlus or SEGA. It includes no game files; you need your own copy of the game. Persona 3 Reload and related names and characters belong to their owners.

## Status

Arcana is in alpha. Both the main story and Episode Aigis have been played through with Arcana. Please report any problems you encounter.

Arcana supports the full Steam game on Windows. If Arcana doesn't recognize your game version, it warns you at startup and disables menu reading. Messages and some exploration features may still work.

## Requirements

- Persona 3 Reload, Steam version (app 2161700), on Windows 10 or 11.
- A screen reader such as NVDA or JAWS. Without one, the mod uses Windows speech.
- A keyboard or a controller.
- Headphones are recommended.

## Install and uninstall

Already on 0.8.0 or newer? Press F2 (both triggers and View on a controller), choose Updates and press Enter on the available version. It installs the next time you start the game. See the [changelog](CHANGELOG.md) for the full list of changes.

1. Download the newest Arcana zip from the [Releases page](https://github.com/ChipsAhoiMcCoy/arcana/releases) and extract it.
2. Copy `dsound.dll` and the `Arcana` folder into the game's `P3R\Binaries\Win64` folder, the one with `P3R.exe` (by default `C:\Program Files (x86)\Steam\steamapps\common\P3R\P3R\Binaries\Win64`).
3. Start your screen reader, then the game from Steam.

To uninstall, delete those two from `Win64`. Settings and logs are in `%LOCALAPPDATA%\Arcana`; delete it too if you want them gone. Saves are not touched. Details and troubleshooting are in [INSTALL.md](INSTALL.md).

## First run

Wait for “Arcana loaded”. Press Space or controller A at each of the caution and photosensitivity notices.

With 3D scenes enabled, Arcana pauses to describe each title screen design the first time you see it. Press Backslash or hold both triggers and press X to hear it again. Press Enter, Space or A to finish the description. When you hear “Press any button”, press again to open the title menu. Use Up and Down or the D-pad to move and Enter or A to choose.

F1 reads the controls for the current screen. F2 opens Arcana's settings. On a controller, hold both triggers and press Menu or View.

## Keys

The game's own controls work as usual. The mod adds:

- F1: The controls of the screen you are on (a menu, battle, conversation or the field)
- Shift+F1: The mod's own keys
- F2: Mod settings
- F3: Turn sonar off or restore the last mode
- Hold Alt: Walk. The game only runs on the keyboard (a controller's stick walks when pushed gently); while you hold Alt the movement keys walk, as holding Shift dashes. Shift with Alt still dashes. Outside Tartarus you always dash without Shift, and holding Shift runs (in Tartarus and Episode Aigis' dungeons you run as before, since a dash there draws the Shadows' notice). The mod's keys work while you hold it, and the mod's walk to a point of interest dashes or runs with you. Auto-walk stops when an encounter takes control, even before its first message.
- For a field attack, use the key shown under Config, Key Configuration Settings, Keyboard, Field and dungeon, Mail, Attack. The game distinguishes Left Ctrl and Right Ctrl.
- Slash: Where am I: date (with the moon: "full moon", or the days to the next one, as the date in the corner counts them), area, yen, unread mail when you can open the phone, and current objective. On a floor of Tartarus or of Episode Aigis' dungeon it adds the Major Arcana cards you have taken in Shuffle Time since you went in, which the game shows only as the Arcana Burst gauge in Shuffle Time ("Arcana Burst: Fool, Justice"): their effects last while you explore
- Shift+Slash: Social stats with their ranks
- Shift+Backslash: Social Links: each arcana with its partner and rank
- Backslash: Repeat the current dialogue, tutorial page, reward card or scene description. In menus, hear the focused item and its position. With no window or menu open, repeat the last message or reward card.
- Right / Left bracket: Next (farther) / previous (nearer) point of interest in the category
- Shift+Right / Shift+Left bracket: Next / previous category, read from its nearest
- Apostrophe: Walk to the selected point of interest (press again, or move, to stop)
- Use 1 for Exits (including doors), 2 for Objects, 3 for Events, 4 for Shadows, 5 for NPCs and 6 for Shops. The first press selects the nearest point in that category. Press again to move farther out, wrapping back to the nearest. Shift+number goes in reverse, starting at the farthest point. You hear the category name only when the list is empty (“No Shadows”). The bracket keys follow your selection.
- 1 to 5 in a battle: quick checks on your party. 1 to 4 are the party's four slots in order (1 is you). The first press of a slot's key says the member's name and HP ("Junpei, HP 180 of 212"); each press of the same key after that says the next part: SP, ailments, buffs and debuffs (with turns left, guarding, charges, shields and walls), the Theurgy gauge, then round to HP again. The name is said only when you move to another slot's key. Shift with the key goes back a part. 5 says the navigator's SP ("Fuuka, navigator, SP 248 of 248"), which pays for her support
- Comma: Select the nearest point of interest of any category, said as the bracket keys say it with its place among all of them, without its category ("Vending Machine, 3 meters, north, 1 of 9"). Press again for the next nearest, wrapping round. It does not walk: Apostrophe or Period then goes there
- Shift+Comma: Back through the same list, toward the nearest; as the first press, the farthest
- Period: Walk to the selected point of interest, as Apostrophe does (press again, or move, to stop)
- Shift+Period: Walk to the selected point and use it: Space is pressed for you once its prompt (check, talk, open) comes up. Arcana skips the prompt announcement when it presses Space for you. If you only walk there with Period, you still hear the prompt. Nothing is pressed where no prompt comes, as at an exit
- Shift+Apostrophe: Party: each member's level, HP and SP, then the navigator's SP
- Semicolon: Describe the area, or while someone talks, describe them; on a Persona or a Shadow in focus (a battle target, a fusion, the compendium, a new Persona speaking after its fusion), describe it; on an outfit in the Equip menu, describe it; on a Social Link in the camp menu, describe its picture
- Shift+Semicolon: The selected point of interest again, from where you stand, with its sound

### On a controller

Hold both triggers (LT and RT) for the mod's keys. You hear a tick and, in the field, the selected point of interest (or the nearest of the current category if none is selected), after anything still being read: opening the layer does not cut speech off. While you hold them the game ignores your buttons:

- D-pad left / right: Previous / next category
- D-pad up / down: Previous (nearer) / next (farther) point of interest
- In a battle, the D-pad is your party instead, as 1 to 4 on the keyboard: up the first slot (you), right the second, down the third, left the fourth; each press of the same direction says the next part. A says the navigator's SP
- A: Walk to the selected point (again, or push the left stick, to stop)
- B (Circle on PlayStation): Describe the area, the person talking, the Persona or Shadow in focus, or a Social Link's picture
- X: Repeat the message, card or description, or read the focused menu item, like Backslash.
- Y: Where am I
- LB: Social stats
- RB: Social Links
- L3: Party
- R3: Turn sonar off or restore the last mode
- Menu: The controls of the screen you are on (like F1)
- View: Mod settings (like F2)

A single trigger waits up to 50 milliseconds by default for the other trigger. If both are held during that time, only the mod layer opens. A quick tap acts as soon as you release it. Holding a trigger past the delay starts its usual action. Pulling the other trigger later still opens the layer, but the first action may already have started.

In top-down mode (always on while you walk freely), the right stick no longer turns the camera while you walk. Push it toward a direction (up is north) to snap to the nearest point of interest that way: you hear its name, any status from the object list, and the distance ("Iwatodai Station, 8 meters"), and its sound repeats from where it is while you hold the stick, even with the sonar off. By default, if you can already hear the point, its sound keeps the same beat as you tilt and release the stick. In Classic mode, the point starts repeating after the route ping and background sonar restarts when you let go. Other sonar points go quiet while you hold it. Shadow warnings and wall tones keep playing. It speaks again when another point takes over. Press RT while on a point to walk there and use it, as Shift+Period does; that press does not dash.

**Filter the right stick scan.** While walking freely, hold both triggers and move the right stick. Arcana says each category as you turn. If the stick is already tilted when you open the layer, you hear the wheel directly. A menu tick means there are targets. For an empty category you hear the game's buzzer and the name followed by “empty”, for example “Shadows, empty”.

Release the triggers to select the last category you heard. Keep the stick tilted to hear a target in that direction immediately, or center it first to scan later. You can select an empty category too. Each new map starts on All. The D-pad list and background sonar keep their own settings.

Clockwise from the top, the choices are **All** (up or up-left), **Exits** (up-right), **Objects** (right), **Events** (down-right), **Shadows** (down), **NPCs** (down-left) and **Shops** (left).

Turn slowly through a crowd. Points in the same direction get separate positions on the stick. Their sounds still come from their actual locations.

### In menus

Every menu (title, camp, shops, the Velvet Room, battle lists and the rest) is the mod's own: it reads each entry from the game's data as you move and moves the game's highlight to match. Use the arrow keys; W, A, S and D do nothing in these menus.

- Up / Down (D-pad): Move through the list, with its position ("3 of 9"); at either end the item is read again
- Left / Right (D-pad) move along a row, change a value, or open or close a group. In the Tartarus terminal, camp Items, gear lists and the dialogue log, Left jumps several entries up and Right jumps down. You hear the destination once. Jumps stay inside the current item filter and stop at either end. Up and Down still move one entry at a time.
- Home / End: First / last item
- Enter or Space (A): Choose. When two dialogue answers appear side by side, Arcana reads the first answer as soon as the game accepts a choice. Use Up or Down to switch answers.
- Tab / Shift+Tab (RT / LT): On a page in sections (a Persona's status page, a member's Stats page), next / previous section with its title ("Stats, Strength 54, 1 of 5"). Page Down / Page Up do the same, also where Tab is the game's.
- Tab / Shift+Tab: Next / previous panel, on screens with more than one
- When item filters are available in camp or battle, Tab or Page Down (tap RT) switches to the next filter. Shift+Tab or Page Up (tap LT) goes back. These use the same trigger delay as other menus.
- Backslash (triggers + X): The focused item in full, with its description
- Ctrl+Down / Ctrl+Up (right stick down / up): Next / previous line of the focused row's details (see below)

Everything else (C to go back, Q and E for pages) is the game's, and if the game moves its highlight (stick, mouse, page change) the mod follows.

**Item filters.** Arcana offers filters only when they can narrow the list. In categories like Skill Cards, Arcana skips "All Items" and reads the first item after the category name. F1 only lists filter controls when you can use them.

Cycle through All Items, Recovery (HP, SP and revival), Damage, Ailments (inflict or cure), Support (buffs, debuffs and charge effects), Protection (reflecting barriers) and Other. The list wraps, skipping effects that match every item or none. An item can appear in several filters. Up and Down move through the matches in game order. Arcana reads your position among those matches and moves the game's highlight to the same item. The on-screen list stays intact.

Each filter change plays the selection tone, even when the same item stays highlighted. Each filter remembers your place while you browse. Canceling target selection returns to the same filter. Closing Items or changing the camp category with Q and E (LB and RB) clears the filter.

**Details.** Every item, skill, piece of gear and setting reads its description right after its name, cost or count and position: "Mediarama, 16 SP, 2 of 2, Moderately restores party's HP." This covers the camp menu's entries and help lines; items and skills in the camp menu, in battle and in fusion inheritance; Equip's gear; skills on a Persona's status page; and Config's settings. The details keys read it again. The details keys also walk what is too long to say on every move: whoever is in focus in battle (HP, SP, ailments, affinities), a party member on the Stats list (Persona, stats, skills), and the acting member after a battle skill's description, starting from the top each time you land on a row. F1 mentions the details keys wherever a row has them.

### Key hints

Key hints are only spoken when you press F1 (or triggers + Menu): the keys of the current menu, battle, conversation (next, log, auto, skip), tutorial (Q and E, or LB and RB, turn pages; each page is read with its position, and a picture is described after the page that first shows it) or field ("Space checks and talks, Tab menu, M map, ..."). Escape is Back / Cancel in menus and battle prompts, except in the contract, where it is the game's; C, the game's own key, works too (on the battle command wheel both are the game's Guard).

Hints follow what you play with: after a controller button they name Xbox buttons ("A reads, B closes"), after a game key they name keyboard keys again, and tutorial button icons switch the same way. The mod's own keys don't switch them. With a controller connected and nothing pressed yet, hints start on the controller.

In a conversation, Auto (Shift, or X) and Fast-forward (Tab, or Menu) are announced on and off. Auto skips the "When a line ends" cue for dialogue it advances. System notices such as “You can now fuse…” still say “Next” or play your chosen sound once they accept OK, even with Auto on. During fast-forward, lines are not read but still go in the log (B); when it stops, the line on screen is read.

### More keys on particular screens

F1 always gives the current screen's keys. These are not described elsewhere here:

- Stats: F (controller: X, Square on PlayStation) adds or removes the focused member: "Junpei joins the party", "Junpei leaves the party". The game allows it only in some places (the dorm, Tartarus's entrance hall, and a few others); elsewhere, such as on Tartarus's floors, it says "The party can't be changed here", and a member who can't join or leave is said so ("Colton can't leave the party"). The change is saved when you close Stats.
- Camp Persona: H releases a Persona.
- Quest: X sorts.
- Compendium: Q and E sort (by Arcana, level or compendium order; a new sort is said), Tab shows registered Personas only (Y on a controller; said as it changes), F locks.
- Registration: Tab marks, F registers.
- Fusion Search: Q and E sort (Personas not in the compendium first, by level, or by Arcana; a new sort is said).
- Shops: Q and E switch member or category, and in a trade list between cards and items.
- Area map: Tab zooms.
- With Network Functions on, press N (View on a controller) in town to hear what other players did today. Arcana reads the date, then each kind of activity (daily life, Social Links, Tartarus) with its share and the activities listed under it. Up and Down read them. Tab (RT) jumps to the next kind. The board opens at your Menu animation speed. Pressing Escape, C or B during opening closes it as soon as the game allows.
- On a class question’s answers, N (View) opens how other players answered, with a percentage for each answer. Focus starts on your current answer. On either online screen, Up or Down while waiting says “Getting other players' data.” Arcana reads the first focused row when the figures arrive. N, C or Escape (View or B) closes either screen.
- Battle: Q on the target list analyzes; A and D, or Q and E (LB and RB), switch target in Analyze. Analyze is a page like a Persona's status: up and down go through the enemy's name, arcana, level, maximum HP and SP, each affinity ("Fire: weak", "Dark: unknown"), its attack type and skills, and its drops; Tab jumps between those sections. Once Fuuka can, N (the pad's View) runs her Full Analysis, as the game shows it, and you hear the affinities it found followed by her remaining SP.

## Mod settings

F2 (or triggers + View) opens the settings from anywhere; the game's Config screen lists them too. The game gets none of your keys while they are open, and while you are exploring it stands still, as under the camp menu: Shadows, characters and the field's sounds wait until you close the settings.

They work like any other menu: up and down choose (at either end a further press repeats the row), Home and End jump, left and right change the value (every row runs from off, or its least, at the left to on, or its most, at the right), Space or Enter (A) steps through values, F1 (Menu) reads these keys, and Escape, Backspace or F2 (B or View) closes (in Mod keys and Sonar volumes, Escape, Backspace and B return to the parent row). Tab and Shift+Tab (Page Down / Page Up, RB / LB) switch category, wrapping. Each row says what it does after its name, value and position. Changes are saved at once to `%LOCALAPPDATA%\Arcana\settings.ini`. The menu plays the game's own menu sounds.

Always on, with no setting: always dash outside Tartarus, the Shadow alerts and the Shadow sight in Tartarus, sounds behind you played lower (in top-down mode, from the south), and keeping your heading through passages (see Top-down exploration).

**Exploring**

- Points of interest range: 60 meters; 20, 40, 100 or 150
- Same floor only: off, on. In a place with several floors (the Strip Mall, Paulownia Mall, the dorm), the points of interest list and the sonar leave out everything on the other floors; the stairs between floors stay
- Wall tones: only while moving; off or continuous (standing still too)
- Wall tone range: 5 meters; 1 to 10 in steps of 1

**Sonar**

- **Sonar** offers Off, Classic and New, in that order. New is the default. Press F3 or hold both triggers and press R3 to turn sonar off or bring back your last active mode. If you are updating from 0.13.0, On becomes New and Off stays Off.
  - **Classic** uses the rhythm and volume of Arcana 0.13.0. At 10 meters you hear a point about once a second. At 5 meters it repeats about twice a second. New points sound as soon as they come into range. Matching sounds stay at least 60 milliseconds apart. Within 2.5 meters of a point, anything more than a meter farther away drops by 10 dB.
  - **New** makes distant points louder and more frequent. Each point starts partway through its first beat. The right stick keeps a point on its existing beat.
- Plays: the selected point only (at any distance), the list's category only, or everything nearby
- Range: 10 meters by default. Choose 5, 10, 15, 20, 30 or 40. Sonar uses the exact distance. At 10 meters a point still sounds. Just beyond that it goes quiet, even if the list rounds the distance to 10 meters. Events and selected-only guidance still sound at any distance.
- Exits (including doors and stairs), NPCs, Shops, Objects, Events, Twilight Fragments: off, on, each kind on its own. Changing one plays its sound
- **Sonar volumes** opens with Space, Enter or controller A. Use Up and Down to choose a sound. Escape, Backspace or B returns to this row.

Set separate levels for Exits (including doors), NPCs, Shops, Objects, Events, Twilight Fragments and Stairs to another floor. Each starts at 100 percent of the overall Sonar volume. Left and Right change it in steps of 10 percent and play a preview. For example, at 50 percent for Sonar and 60 percent for NPCs, the whistle plays at 30 percent before Master and distance adjustments.

Zero silences that sound in the field, when focusing a point and in Sound test. The route ping still plays. The Exits switch under Sonar still controls both doors and stairs for background sonar.

**Tartarus**

- Shadow sight range: 10 meters; 2 to 16 in steps of 2. How far from the edge of a Shadow's sight you start to hear it
- Strike assist: off, on. In Tartarus, when you attack, you turn to the Shadow your strike can reach, whichever way it is (with no Shadow in reach, to a breakable object)
- Relaxed Reaper rate: off, on. In Tartarus, you can stay on a floor twice as long before the Reaper comes (about six minutes on a normal floor instead of three); Fuuka's warning still comes shortly before it. Turned on while on a floor, the time left there doubles (and halves when turned off)
- Slower Shadow reactions: off, on. In Tartarus, a Shadow that spots you waits a full second before it chases you, or before a rare Shadow runs away. The game's own wait is 0.8 seconds, and half a second for a rare Shadow

**Battle**

- Always advantage: off, on. Every battle you start by touching a Shadow begins with your advantage, as if you had struck it from behind: also when you strike it face to face and when it reaches you first. Boss and story battles stay as the game has them.
- HP and SP at each turn: off, on. Each turn says the acting member's HP and SP after their name. Off, a turn says whose it is and the target; 1 to 4 (triggers + D-pad) read your party's HP and SP, and Backslash the whole summary. Off by default

**Dialogue**

- Voiced dialogue: not read (the voice plays alone), speaker's name only, read aloud. Unvoiced lines are always read. A voiced line is not read even if its voice is silent (voice volume at zero): choose read aloud then. A speaker is named only on the first of their lines in a row
- Read voiced exploring lines: off, on. Fuuka's and the party's voiced lines while you explore (Tartarus, the full moon operations) are read aloud as their voice plays, whatever Voiced dialogue says: useful with Japanese voices. Lines in battle are not read. Off by default
- When a line ends: off, say Next, page turn sound, message chime sound, cursor tick sound. The cue when a line waits for you to continue: on a voiced line when the voice finishes, on an unvoiced one after the reading (a sound plays as the reading begins on screen readers that can't report its end, such as NVDA)
- Read subtitles: off, on. The screen reader reads the subtitles of movies and cutscenes. They are in the log (B) either way. Off by default

**Audio description**

- Movies can be off, read by the narrator or read by your screen reader. The narrator lowers the movie sound while speaking. Turning Movies off also disables extended descriptions.
- Extended movie descriptions are off by default. Turn them on for more detail at 342 moments in 28 movies across the main story and Episode Aigis. The soundtrack fades out as the movie pauses for your screen reader to describe the action, even if you chose the narrator. The fades are shorter near dialogue. Press Backslash or both triggers and X to repeat it. F1 lists the controls. Press Enter, Space or controller A to continue, even while the reader is speaking. You'll hear the same continue sound as in a 3D scene, then the soundtrack fades back in. With the game's Auto on, the movie continues after the same reading time as a 3D scene. Tab or the Menu button opens the game's pause prompt, even during a description. Follow the spoken prompt to resume or press the same button again to skip. Other movies, including openings and credits, keep your regular Movies setting.
- Theurgies can be turned on or off. When a description plays, the battle music continues while the screen reader describes the whole Theurgy. Press Enter, Space or A to play it. Tab and the controller's Menu button do nothing during the description. With the default 3D setting, each Theurgy is described once. Choose On for 3D scenes to hear it every time.
- 3D scenes default to Suppress repeated descriptions. The screen reader describes each scene once, including repeated activities and Theurgies. Choose On to hear repeats or Off to skip 3D story and battle scene descriptions. Your saved choice is preserved. Arcana remembers confirmed descriptions in seen-descriptions.txt beside settings.ini. Delete that file to hear them all again.
- With 3D scenes enabled, Arcana describes the title screen and how the scene changes when the menu opens. You'll hear each of the four descriptions across the main story and Episode Aigis once, even if you choose On. If the wording changes in an update, you'll hear the revised description once. Press Backslash or both triggers and X to repeat the description while it waits. Press Enter, Space or A to finish it, then follow the game's usual “Press any button” prompt.
- Each description in a 3D story scene pauses the scene like a message window, with its sounds, and your screen reader reads it; once it is said you hear "Next" (or the sound chosen in "When a line ends"), and Enter, Space or A goes on. A press also stops the reading, as it does in a message window. With the game's Auto on, it goes on by itself after about the time a screen reader takes to read it (2 seconds, or 0.06 seconds per character for a longer one). Backslash reads the description again, and F1 names the box's key. Fast-forward skips descriptions. These descriptions are in the log (B). A battle's posed moments wait the same way, with a full description: a boss's entrance (what it looks like), a big reveal mid-fight and a member's first summon; while such a box is up, Tab and the pad's Menu button do nothing. Theurgies wait the same way (see Theurgies). A battle's quick moments (a boss falling, the monorail speeding up) are read as they play
- Story cut-ins are on by default. Turn them off to skip the brief descriptions of facial expressions before dialogue. Dialogue, full-screen pictures and 3D scene descriptions keep their own behaviour.

**Volume** (sliders run from 0 to 100 percent in steps of 10)

- Master: 100 percent. Every sound the mod plays, not the game's own
- Sonar: 50 percent. Changing it plays a sonar sound
- Wall tones: 50 percent
- Shadow sounds: 50 percent. The Shadow cues and the controller layer's tick
- Audio description: 100 percent. The narrator of the animated movies
- **Output device** starts on Windows default. Use Left and Right to choose a playback device by name. A tick plays on the new device at the Shadow sounds volume. This routes Arcana’s sounds and recorded movie descriptions together. Game audio, including the game’s menu sounds, and screen reader speech keep their own outputs.

If the selected device is unavailable, Arcana uses the Windows default and remembers your choice. If you stream, check the Output device row before going live. After reconnecting a device, reopen F2 to refresh the list and try the saved device again.

**Controls and help**

- Menu animation speed: off, 4 times, 8 times, 16 times. While a menu is up (the camp menu, the Velvet Room, shops, the save list and the other menus the mod reads), the game runs that many times faster while the menu is busy, so menus open, close and change sooner and take your keys sooner. A menu waiting for your key runs at normal speed, so idle lines (Igor's, the shopkeepers') keep their pace. The game's menu sounds still play, and the characters on screen (the hero at the fusion table, the camp's party) move at their normal speed. In battle only a menu's opening is sped, before it takes your keys: the command wheel as a turn starts (the game holds its keys for a third of a second) and the battle's lists as they open (the Theurgy list's opening took almost a second); every attack, skill and enemy action keeps its normal speed. After the fight, Shuffle Time and the victory screen are sped while they animate (the cards dealing and playing their effects, the results pages sliding in), and run at normal speed while they wait for your key. In conversations, ordinary choice lists open and close at menu speed so you can confirm sooner. Side-by-side story choices, dialogue, voices, Social Link rank cards and scenes keep their normal pace. After you end the game over poem, the fade and the list of what to do run at menu speed. 16 times by default
- Trigger delay lets you choose Off, 25, 50 (default), 75, 100 or 150 milliseconds. It applies to game controls, menu sections, item filters and RT while scanning with the right stick. Choose a longer delay if pressing both triggers sometimes activates a single trigger first. Off makes single triggers act immediately.
- Mod keys: Space or Enter (A) opens the list of the mod's keys, where you can change them (below)

**Language**

- Language of the mod: the game's language, English, 日本語, Français, Italiano, Deutsch, Español, Português, Polski, Türkçe, Русский, 한국어, 简体中文, 繁體中文. Everything the mod says itself (menus, hints, places and portraits, the looks of Personas and Shadows, audio descriptions) in that language; the game's own text is in the game's language either way. On "the game's language" by default: the mod follows the language Steam runs the game in. In any language but English, the descriptions of the animated movies are read by your screen reader too (the narrator's voice speaks English only), so Movies shows the screen reader. Translations are in `Arcana/assets/lang`; a line with no translation is said in English

**Updates**

- The first row tells you which version you have. If you hear “Enter checks for updates”, press Enter or controller A to check. When you hear that a version is available, press Enter or A on that row to download it.
- To hear the release notes first, move down to the “What's new” row and press Enter or A.
- You can keep playing during the download. Return to the first row to check progress. Arcana checks the download against GitHub's checksum and unpacks it into `Arcana\update`. Once you hear that the update is downloaded, restart the game to install it. If the update fails, the installed version stays in place.
- Check at startup is on by default. Arcana checks GitHub when the game starts and announces each new version once. You choose when to download it. GitHub sees your IP address. Arcana sends no details about you or your game. Turn this setting off to check manually.

**Mod keys** lists every keyboard key of the mod as a row: what it does, then its key ("Walk to the selected point of interest, Apostrophe"). Keys that go back with Shift (Shift+Comma, Shift with a number key) are not listed: they move with their key, so if Comma becomes K, Shift+K goes back. Enter (A) on a row, then press the new key, with Shift if you like (not for a key that goes back with Shift): it is said and saved at once to `%LOCALAPPDATA%\Arcana\keys.ini`. A key another of the mod's actions already uses swaps with it (that action takes your old key, and you hear where it went). The keys the game needs (W A S D and the arrows, Space, Enter, Escape, Backspace, Tab) and Ctrl or Alt chords are refused with the game's buzz, and the row waits for another key. Escape (B) cancels. Delete (X) puts the focused key back on its default; the last row, Reset all keys to default, puts every one back. The first row, Read all keys, reads them all at once, as Shift+F1 does. Escape or Backspace (B) goes back to the settings, on Mod keys; F2 (View) closes the settings. This document names the default keys. The controller's keys (both triggers held) are fixed.

**Sound test** plays each of the mod's sounds with Space or Enter (A), whatever is switched off, and says what it means: each sonar sound (and one played from behind you), the Shadow's growl (plain and hunting), the Shadow alarm and losing you, the Shadow sight sizzle (far, and at the edge) and the hum while a wall hides you, the two strike-reach rings, the four wall tones, the controller tick and the stairs' knocks.

## What is covered

### Story, messages and movies

- Dialogue, inner thoughts ("Thinking: ..."), system notices and their pages, controller notices ("A device was disconnected"). Subtitles of movies and cutscenes only if turned on in the settings.
- Choices: the highlighted answer and its position, as the list appears and on every move ("Go with this, 1 of 2"). A script that asks you to pay (the late-night TV shopping) says the price and your money first ("Price 2980 yen, you have 4800 yen").
- The log (B, in the field or a conversation): each line as you scroll, opening on the newest; Space replays its voice. Lines from before this session are said to be earlier. It also holds what the game's own log leaves out, in the order it was said: the navigator's and the party's remarks while exploring, and audio descriptions. Closing it in a conversation reads the line on screen again.
- The party's voiced chatter while exploring, and the navigator's and party's remarks in battle, are not read over the voices; they stay in the log. Arcana reads unvoiced lines, lines with short reactions and written warnings that reuse a different voice line, including gatekeeper and Monad prompts. Read voiced exploring lines (F2, Dialogue) reads the exploring ones aloud too. In Tartarus, speech and the log name the navigator who made each floor announcement.
- Movies: "Movie paused" (Enter or A pauses and resumes; Tab or the Menu button skips while paused, so twice from a playing movie). Every animated story movie, including both openings and both credit rolls, has audio description. In the main story and Episode Aigis, the narrator describes actions, gestures, changes in facial expression, flashbacks and important text. Most descriptions fit between lines of dialogue. The English narrator follows the English cast's pronunciation of names, including "EYE-giss" for Aigis. When a key visual falls during uninterrupted dialogue, a brief description may overlap it. A recorded message watched on a laptop is left undescribed so you can hear every word. During the main story credits, the narrator describes the portraits and the scenes that play inside them. Press Backslash during either credit roll to hear the names on screen. From a second playthrough on, the ending's credits can be paused with Enter (A) and skipped with Tab (the Menu button) while paused, and say so. The credits Z (L1) opens from the title menu are announced too: Enter (A) pauses them, and Tab (the Menu button) skips them while they are paused.
- 3D story scenes (the main story, Social Links including all ten Devil ranks, outings, Elizabeth's requests, moments in the field and Tartarus) are described too, in the second person ("You walk into the lounge"): a description pauses the scene like a message window until you go on. Descriptions include gestures and visual cues such as sweat drops beside a character’s head. Scenes whose dialogue already says everything are left quiet. When a teammate joins you on a walk with Koromaru, the descriptions name them. With repeat suppression on, you hear the walk once for each teammate. By default, repeated scenes such as job shifts, meals and studying are described the first time only. A battle's own scenes (a full moon boss's entrance, the turns of its fight, its fall) are described the same way, with the same settings. Episode Aigis's scenes are described as well: its story, its hangouts, its dungeon and its battles.
- Story cut-ins briefly show a character’s face to emphasise a line. The screen reader describes the expression before the line, for example “Yukari gives a slight smile.”
- Pictures shown full screen are described as they appear (a class question's chalkboard, a sketch in the story).
- Semicolon (triggers + B) while someone talks with their portrait up describes them as the portrait shows them now: their look, the outfit (uniform, winter coat, swimsuit, yukata, combat gear...) and how they stand. Every outfit of every character with a portrait is described. Press again on the same line to hear the setting, including the Velvet Room and seasonal scenes.
- Semicolon (triggers + B) on a Persona or a Shadow describes how it looks, written from the game's own 3D models: every Persona (the DLC ones too) and every Shadow, recoloured siblings and bosses included, and the people you fight. It works on the enemy or party member under the cursor in battle (a party member: their Persona), any Persona status page (a fusion's result, a level up, the camp's Persona list, Shuffle Time), the fusion and search lists, the compendium (registered entries only) and the registry list. In a late-game battle, press again on the same target to hear your surroundings. After a transformation, the first press describes the new appearance.
- Semicolon (triggers + B) on a Social Link in the camp menu, or on its page (the link or one of its people), describes the picture the menu draws beside it: the person, or for the team the collage of faces, which grows as members join. On the old couple's page, each of them has their own.
- Messages (Ctrl, or the morning's "I've got a text message..."): each mail as sender and title, "new" when it arrived since you last looked at the list (it stays new while the list is open) and "unread" for an older text you have not opened yet; Space reads it, Escape closes. Arcana always names each emoji in order, including repeats, in mail subjects, message text and dialogue. Backslash repeats the open message. The reply choice that follows is read like any choice. You hear "New mail" with the area's name if you can open your messages on arrival. Otherwise, you hear it once you can open them, as long as the new mail is still unread.
- A new day: the date, weekday, time of day and moon as the day-change screen starts ("April 7, Tuesday, Morning. Waxing gibbous moon"), and a new time of day as its screen plays. A date reached any other way (a load, a story jump) is said once you can walk.
- Game over: "Game Over" and the poem are read whole; one press of Space or Enter (A) ends it and goes to the choices (one pause sound, then a short fade), each read with its description.

### Start of the game

- The caution and photosensitivity notices stay up until you press Space or A, instead of moving on after 7 seconds.
- Title screen, title menu and difficulty selection with descriptions in both New Game and New Game+. If you decline the final Merciless prompt, focus returns to the difficulty list.
- The contract is a menu ("First name, blank, 1 of 3", "Last name", "Done"). Enter (A) on a name opens it for typing; each letter typed or deleted is said, the left and right arrows, Home and End read the character they land on, up and down read the whole name, and Enter saves. Enter (A) on Done signs. On a controller, A on a name opens the mod's on-screen keyboard (QWERTY: a row of digits, three rows of letters with dash, apostrophe and period, then Space, Capitals, Erase and Done): the D-pad moves across the keys ("w, 2 of 10"; up and down say the row; at an edge a further press says the key again), A types the key, B erases the last letter, Y turns capitals on or off (a name's first letter, and one after a space or dash, is a capital anyway), X reads the name so far, and Start saves the name. The mod's layer (both triggers) works while it is open: triggers + Menu reads these buttons. B with nothing typed closes the keyboard and leaves the name blank. A keyboard still works while it is open. Steam's own controller keyboard (Big Picture, Steam Deck), which a screen reader does not read, is never used here: the mod's keyboard takes its place.

### In the field

- When you arrive or load a save, you hear the area once, including any room and floor shown on the game's banner ("Iwatodai Dorm, Hallway, floor 2").
- You hear the objective when it changes ("Objective: Head to the faculty office"). A step marked with "!" on the minimap adds "marked on the map". A step marked "NEW" that you haven't seen before starts with "New objective".
- Interaction prompts interrupt speech as you walk so you hear who or what you can interact with now ("Check: Vending Machine", "Go to: Iwatodai Station"). Arcana reads devices and prompts that already say what you do by name alone. For a Social Link partner, you also hear their arcana and rank ("Talk: Kenji Tomochika, Magician, rank MAX").
- Items and money gained or spent ("Got Bead times 3, 500 yen"), and party HP or SP changing outside battle.
- Achievements as they unlock, with their name and what they are for ("Achievement unlocked: SEES the Day. Joined the Specialized Extracurricular Execution Squad."), in your Steam language: Steam shows them only in its overlay.
- Press Semicolon or hold both triggers and press B (Circle) to hear the layout of the current area. Directions use fixed landmarks such as entrances and stairs, wherever you are in the room. When a portrait is visible, the first press describes the speaker. Press again on the same line to hear the surroundings, including restaurant and shop interiors, school rooms, bedrooms and the Velvet Room. If the place is unknown, this key no longer repeats a scene action. Outdoor descriptions follow the time of day, the season and story changes.
- The town map ("Go Elsewhere") opens on your current destination. Up and down follow map order ("Paulownia Mall, 2 of 3"). You can also move around the map with the stick. Each destination announces its markers for requests (!), Social Links and Linked Episodes (!!). Press F or X on a controller for Town Info. You hear the names and status on the Social Links panel or the shops, places and availability in the Facility Guide, followed by the destination description. Space opens the entrance list, which says when an entrance is closed.
- Press M in town, at school or in the dorm to open "Where should I go?" with "Town Map" first when available. Each stop announces nearby markers from its floor preview, such as "1F Faculty Office Hallway, 3 of 8, Social Link". Multiple markers of the same type include a count. When several stops share a floor, Arcana lists each marker at the closest stop on the map. If the map opens showing your current floor, you still hear the markers for the highlighted stop. Where the story allows no travel, M opens the area map instead (Escape or C closes it). Other town keys: H saves anywhere, Ctrl opens messages, B the log.
- SELECT lists (the shrine's fortune and the like): the activity and question, then each entry. The rooftop garden lists each seedling with how many you own and what it grows, in how many days.

### Points of interest

Points of interest come in categories, each listed nearest first, empty ones skipped:

- Exits include ways into another area and doors to rooms, named for where they lead. Press 1 to find classrooms, offices, dorm bedrooms, the Velvet Room in both stories and Monad passages. A door between two rooms is listed once. Stairs you walk to another floor of the same place are here too ("Stairs to floor 2"); walking onto the floor says "Floor 2". In the July full moon's hotel, its staircases by the floor they lead to ("Stairs to floor 3"). In the August full moon's underground base, the sloping tunnels between its levels by the depth they lead to ("Way down to 21 meters", "Way up to 17 meters").
- Objects: everything else you can check, including the glowing Twilight Fragments ("Twilight Fragment"), the few things a fragment lies by ("Sword and Staff Statue, Twilight Fragment", until you take it) and in Tartarus the crystals that give one ("Twilight Fragment crystal"). Picked up or broken ones leave the list.
- Events: spots that start a fight or scene when you walk into them ("Gatekeeper" on a Gatekeeper's floor until it is beaten; "Large Shadow" where a full moon's operation reaches its boss, such as up the Moonlight Bridge; a door or exit that leads to it says so after its name and is listed here too: "Club Escapade, Large Shadow"), and the place the story sends you when the game marks it on the minimap with a "!": that place is also said with "objective" after its name in its own category ("Faculty Office, objective").
- Shadows, in Tartarus.
- NPCs: by name. Social Link partners with their arcana ("Yukari Takeba (Lovers)"), or as the camp describes them before you meet ("Jersey-Wearing Student (Chariot)"). After the name, what the icon over their head says: "something to say" (the game's speech bubble: the students guides tell you to talk to), "overhear" (an ear over people chatting: listen in), "already spoken to" and "already heard" once you have, "Social Link", "Social Link, reversed", "hangout", "Linked Episode", "request", "study group", "walk". Nothing after the name means the game shows no icon over them.
- Shops include the Police Station, other businesses, places to eat, vendors, vending machines and Monetary Offering at Naganaki Shrine.

A point is read with its name, distance, clock direction (12 o'clock is where pushing forward walks; in top-down mode, the compass) and position: "Iwatodai Station, 6 meters, 2 o'clock, 1 of 3". The category is said first when you change it or open the controller layer. The list includes your floor and other floors you can walk to by stairs, such as Mandragora above Paulownia Mall's fountain. Things past a closed door appear once you go through.

In Tartarus, stairs, teleporters, doors and the Gatekeeper are listed at any distance in your section. At a Monad Passage, use Exits to find "Enter Door" on the main floor. Once inside, the list, right stick and sonar follow you through each door. Only points in your current section appear. Press 3 (Events) to find an unbeaten boss by the name "Large Shadow". Walk toward it to reach the prompt asking whether to fight. After crossing a door, wait until you regain control before choosing a new point. Auto-walk ignores requests made during the crossing.

Auto-walk sets off without a word. Arcana skips prompts for things you pass. At your destination you hear the prompt unless Shift+Period or RT activates it for you. Auto-walk turns you to face what you walked to. In Tartarus, it stops facing a breakable object as soon as you hear the strike-reach ring. For “Head Up,” it looks for a way onto the steps if the route ends against a side wall. Stairs and doors end the walk on the far side.

In Paulownia Mall, you can walk to Elizabeth or the Velvet Room from Fountain Square in one command when they're available. Auto-walk pauses during the Back Alley fade and continues when you regain control. This works in both directions, including during story events that use a different alley entrance.

With the sonar on, landing on a point (or Shift+Semicolon) plays its sound at any distance. Its rhythm follows your distance to it. Other sonar points go quiet for about 3 seconds or while you hold the triggers. Walking ends this focus. You can still hear wall tones and Shadow warnings.

### Tartarus

- The block and floor ("Thebel, floor 3"); stairs ("Head Up") and the Monad door ("Enter Door") under Exits.
- Shadows by kind ("Shadow", "Strong Shadow", "Rare Shadow", "The Reaper"), with the sound cues under Sounds. The list and right stick add any current ailment after the kind, such as "Shadow, Enraged, 12 meters". You can also hear "Confused", "Afraid" or "Distressed".
- Chests by kind ("Treasure Chest", "Rare Treasure Chest", "Gold Treasure Chest", "Locked Treasure Chest, 2 Twilight Fragments"); items read as you pick them up; opened chests leave the list.
- Breakable objects; a missing person under NPCs until rescued, named once the police notice shows it ("Missing Person, Ayako Yoshimoto"; walk into them to rescue them), at any distance on the floor.
- Terminals: each floor you can travel to with its block ("Floor 5, Thebel"), the furthest marked; Space travels.
- M opens the floor's shortcuts ("Where should I go?"), each once you have found what it leads to: Go to the Next Floor (the stairs; it takes you up from anywhere on the floor), Use the Teleporter (the terminal's floor list), Return to Entrance, Enter Monad. Space takes one; Escape or C closes. With none found yet you hear "No shortcuts found yet" and the floor.
- Auto-Recover (Y, or RB) and the entrance clock read the new HP and SP. N (View on a controller) is the game's Navi: the navigator's support skills, such as Jamming, Escape Route and Tartarus Search, as the story unlocks them: her line, then the skill under the cursor with its cost, then her SP (Shift+Apostrophe reads the whole party). They and the other helpers speak through messages.

### Camp menu

Tab opens and closes it; Escape backs out of a submenu. Each entry reads with its position (the help line is on the details keys); one the story has not opened says "unavailable".

- Item and Skill: items with how many you own ("new" on one you haven't looked at); choosing who casts or receives reads each member's HP and SP, then the new HP.
- Equip: each piece of gear says its stats and its Effect ("Life Sash, effect +30 HP", "Power Band, effect Strength +1"), in the slot list, the gear lists and the shops. Gear with the same name can have different effects, especially in Episode Aigis. Each row reads the effect of that particular piece. A gear list says how each stat compares with what the member wears ("attack 125 down") and "new" on gear you haven't looked at; F (X) reads the item again with its description. An outfit's description ends with what it looks like (the item list and the shops read it too); Semicolon on an outfit, or on the Outfit slot, reads only that.
- Persona: one Persona at a time as its status page, read as lines in sections that Tab and Shift+Tab (RT and LT) jump between: the Persona, arcana, level ("equipped"; Space on this line equips it) and EXP to next level; Stats ("Strength 54"); Skills with costs ("passive" on a skill that works by itself, with no cost); Learns later, with costs and levels; Affinities ("Weak to Light", "Repels Fire Wind"); Description, the Persona's lore as the game tells it. Q and E (LB and RB) switch Persona. While the page opens, an early Tab is ignored. Once you hear the Persona’s name, Tab jumps to Stats. The same page is used in the Velvet Room.
- Stats: each member with level, HP, SP and Persona ("Yukari, level 3, HP 74 of 74, SP 61 of 61, 2 of 3, Io, Lovers, level 3"). Once you have more members than the party holds, each says whether they are in party, reserve or the navigator ("Yukari, reserve, level 90, ..."), here and in the member lists of Skill, Item, Equip and the shops. Space opens their page as lines in sections that Tab and Shift+Tab (RT and LT) jump between: the member, their EXP to next level, attack type, attack and defense ("7698 EXP to next level. Attack type Slash, attack 188, defense 186"), your social stats with how far each is from its next rank ("Academics 4 Smart, 1 point to the next rank"), their Persona, its stats, skills, affinities, and once they know one, their Theurgies (each with its effect) and what fills their gauge; Q and E switch member, or to Tactics ("Yukari: Direct Commands"; Space opens it).
- Theurgy: once someone knows one, Z on a member's page opens the list (on a pad, the page's Theurgy section reads the same) ("Makoto, Cadenza, 1 of 2" and its effect): left and right choose, Q and E (LB and RB) switch character, F (X) reads what fills their gauge and their Combat Characteristic. A Social Link event that grants one says so ("New Theurgy: Cyclone Arrow. ..."), and the Personality card a hangout ends on is read: the member, their gauge condition and the characteristic gained ("Characteristic: Buff Boost. Increases the effects of buffs on self."). A member's Stats page lists their characteristic in its Theurgy section.
- Social Links: the list says when a link is reversed or ready to rank up. Space opens its page on the link and its latest memo, then each person's profile; Q and E switch link.
- Quest: Elizabeth's requests (from May 10, also at her counter): title, "new", status and deadline, then task; F (Info) reads the request in full: task, progress ("Progress 120 of 200"), reward, Elizabeth's details and difficulty ("Difficulty 3 of 5"), and Up/Down there step through them; Space accepts. Missing Persons (E): each case with its number, name once known, status and deadline, and the profile of each person identified.
- Calendar: left and right move a day, up and down a week, each day read with its weekday and plans (a day with nothing planned says only its date, moon and jobs); Q and E change month; F opens the part-time jobs, each with its time, pay, place and whether that day takes it. The calendar on the wall of your dorm room opens the same calendar.
- System: Config (each page, then each setting with its value and position, "Vibration: on, 1 of 24"; left and right change it; Space saves, H restores defaults; Key Configuration reads each binding, Q and E (LB and RB) switch between Keyboard, Mouse and Gamepad, left and right between its categories, and F (X) changes a key; BGM rows open a playlist with Space or the right arrow, in two sections that Tab and Shift+Tab jump between: Modes (Default, Random, Favorited, each said with what it does) and Tracks; Space sets one, said as "current"; F (X) plays or stops a track, said as "playing" and "stopped"; E (RB) marks or unmarks a favorite), Dictionary, Tutorial (tabs Q and E switch; button icons read as key names), Save and load, and Rewind (each day you can go back to).
- Save and load announce the name, date, holiday, time of day, moon, level, difficulty, location and play time where shown. A save that starts another playthrough says “Clear data, start a new game.” Once that playthrough is underway, its saves say “New Game Plus” and include the full slot details. Episode Aigis saves keep their details alongside any completion badge.
- Learning a skill (a skill card, or a level up): the skill, then the Persona with its stats and skills; Q and E switch Persona on a skill card's page (a level up keeps its Persona), Space learns. When the eight slots are full the arrows move over them (two columns of four), each read with its cost and what it does; Space forgets it, Escape goes back. If a skill is about to change, each change is said ("Bufu would become Spirit Drain").

### Social stats and Social Links

- "Stats up" screens: each stat that rises, and rank ups with the game's rank names.
- When you form a Social Link or reach MAX, Arcana announces the change and reads the poem in the game's text language. The game's narration still plays in your chosen voice language. The poem has two passages for a new link and four for MAX. Space or Enter (A) advances one passage, even while the voice plays. Backslash (both triggers and X) repeats the current passage. The usual end cue plays when a passage finishes. With Auto on, the passages follow the game's narration.
- When the card turns, Arcana reads the link, partner and rank. A rank up with no poem still comes in one line.
- Points earned in a conversation: "Bond deepened: Magician, 3 points", with "ready to rank up" when the next rank is reached.

### Battles

Each turn uses the game's own keys (F1 names those open this turn). A turn opens with whose turn it is, then the target with its health, buffs, debuffs (and Charged, Concentrating, a raised critical rate, a reflecting shield, an elemental wall, a nullified resistance or Stagnant Air) and the affinities you have found ("Junpei. Cowardly Maya, 35%, Down, weak to Slash, Fire"); unavailable commands are named. "HP and SP at each turn" (F2, Battle; off by default) adds the member's HP and SP after their name ("Junpei, HP 99, SP 17"). Moving the target adds its place ("1 of 2"); targets do not wrap. Backslash reads the whole summary: whose turn, their HP and SP, and the target.

- Keys: Space attack, E skills, R items, C guard (asks first), Q analyze, W tactics, Tab rush, A and D or left and right change target, S survey (up and down go through everyone), F assist, T Theurgy when "Theurgy ready" is announced. In the Theurgy list, F (X) opens the member's Personality page: what fills their gauge and their Combat Characteristic are read.
- Skill lists read the name and the HP or SP amount shown for the acting character, including cost reductions such as Arms Master. Arcana adds "not enough" when you can't pay it now and "hits a weakness" when an enemy has a weakness you've found to its element (items and Theurgies too, and "can hit a weakness" on the Shift list). The target list adds an enemy's affinity to that element while you haven't found it ("Fire: unknown"). Space confirms, Q and E change Persona, F shows its status page. A skill or item that hits a whole side asks once ("Use Mazio Gem on all enemies? Space to confirm, Escape to cancel.").
- What enemies and members acting on their own used, damage, healing and defeats ("2 Cowardly Maya defeated"); on a target you chose, the number alone ("14 damage"). An action that hits the same one several times (a skill that strikes six times, a weapon that hits twice) is said hit by hit, and its last hit adds the total ("Makoto 26 damage, 147 total"). Every number is said as its hit lands. Your own choices are not read back. A plain attack by a member acting on their own (on orders, or in Orgia Mode) is named ("Aigis: Attack"). Ailments as they are taken and as they end, Orgia Mode and its Overheat too ("Aigis enters Orgia Mode", "Aigis overheats", "Aigis is no longer overheated"). A retry after a game over says "Party fully restored".
- Hits can announce "Weak", "Critical", "Resist", "Miss", "Null", "Repel" or "Drain". An attack against a group names each affected target. After "Repel", you hear what happened to the attacker, such as "Makoto 49 damage" or "Null on Makoto". You hear "Drain" even at full HP, including when the attacker absorbs a reflected hit.
- Spirit Drain and Soul Drain announce how much SP the target lost and how much the caster recovered. If the caster reaches maximum SP, the two amounts can differ.
- Check party members with 1 to 4 (both triggers + D-pad) or the navigator's SP with 5 (both triggers + A). These shortcuts work inside battle submenus and keep your place in the list. See Keys.
- Details of whoever is in focus (Ctrl+Down, right stick): name and level, HP, SP, ailments and buffs with turns left, guarding, affinities found, and for a party member their Persona, stats and Theurgy gauge. In Analyze also its arcana, level, maximum HP and SP, affinities, attack type, skills and drops, as far as the game shows.
- "S.E.E.S. advantage" or "Shadow advantage" at the start; "1 More! Shift available", after which B (Shift) passes the turn; the All-Out Attack prompt once with its buttons.
- Tactics (W): "Give an order?", each member's order, and the orders. Rush (Tab) lets the party fight alone; Tab or C (the Menu button or B) stops it.
- A battle against the clock (the Priestess on the monorail) says the time left at the start, with each of your turns, every 5 minutes, at 1 minute, 30 and 10 seconds, and when the story cuts it short.

### After battles

- Shuffle Time opens with the Arcana Burst gauge ("Arcana Burst 2 of 13: Justice, Hermit"), then reads every card's effect as they are dealt, with its position, and says when you may take more than one ("choose 1 more"). A skill card says how many you own and what its skill does; a Persona card the game marks NEW (one you neither carry nor have registered) says "new"; a Persona card's status page is read. Arcana Burst's row reads the same ("Arcana Burst. choose 2"; C cancels the last pick).
- Persona Overstock: the new Persona ("Gain: ...") and each one you hold; Space releases the one chosen, F shows its stats (there Q and E go through them and Space releases the one shown).
- The victory screen puts each thing on its own line: EXP (with the bonus the heading marks: "with the Theurgy bonus"), money, items ("No items obtained" when there are none), each level up, the hero's level-up page, and the status page of a Persona that learned a skill. Each page says only its first line with its position ("3394 EXP, 1 of 3"); the up and down arrows go through the rest. Level-ups that slide in say their first line, and the focus goes there. Space or Enter goes on.

### Velvet Room

- Its menu (Fusion, Summon from the Compendium, Register to the Compendium) and the fusion method.
- Dyad Fusion: each Persona with arcana and level; on the second list each row also says what the pair makes ("Apsaras, Priestess, level 2, makes Nekomata, Magician, level 3") or "cannot fuse", and whether it is above your level or already in stock. Right and Left step through the result's details.
- The result page is the status page, with the Social Link bonus ("Social Link bonus: rank 8, 32793 EXP, up to level 28"); Q and E page to the materials.
- Inheritance: "Choose skills to inherit, up to 2.", each skill with its cost, and "chosen, 1 of 2 picks" as you choose; Igor's "Is this Persona acceptable?" adds what it inherits. "Fusing." marks the animation. Tab (the Menu button) pauses it and offers to skip it: "Paused. Tab skips, Escape resumes." Tab again skips to the new Persona. The bonus level up is a page too ("Agility 21, up 7", new skills marked "new").
- Fusion Search names each Persona your stock can make and from which two; Special Fusion lists recipes with materials and how many you have.
- The compendium reads registered Personas with their price and says which are in your stock (one not registered yet is "Unknown"); Registration lists your Personas, then their status page.

### Shops

- Weapon and item shops: items with price and stats, descriptions, how many you own, why a row can't be bought ("not enough yen", "out of stock"), "How many?" with the total as you change it (up and down by one, left and right by ten), and the buy and equip prompts.
- Mayoido Antiques (from July): Fuse Equipment, Trade Card, Trade Item, each entry with how many you own, its stats and what the trade needs ("needs Topaz 3, you have 1").
- Vending machines say how many are left. Be Blue V's job is read as choices.
- At Be Blue V in either story, choose treatment to relearn a teammate's forgotten skill. As you scroll, Arcana reads each skill's name, the HP or SP amount shown for that teammate, position in the full list and effect. Passive skills say "passive." Press Enter or A to choose a skill, then select the slot it replaces. Arcana announces the swap ("Learned Garu, in place of Pulinpa").

## Top-down exploration

The game's camera sits behind the hero and turns, so a sound "ahead" kept changing direction. Top-down mode (always on while you walk freely) presents the field the way Dark Vision does:

- While you walk freely the camera faces north, even when you move sideways or the game tries to swing the camera behind you. The scene cameras some places switch to (by the Velvet Room's door, the station, your room) are turned off, so the north camera shows everywhere. Up always walks north.
- The game's sounds and the mod's are heard from where you stand with north ahead, as if from above.
- North is the corner map's up, place by place: where the game draws a map turned (Port Island Station, your room, the Command Room), north turns with it.
- Where the game moves you into a room turned around, that room is turned so the way you walked in stays up. The back alley to the Velvet Room: walk north up the passage from Fountain Square, and up keeps leading along the alley to the door while down leads back out. The school rooftop: its stairs turn back on themselves, so on the roof up leads away from the stairwell door and down leads back to it. Compass words in a turned room follow the turn. Only rooms with a single way in whose turn the game's own data gives exactly are turned.
- In Paulownia Mall, aim straight up at the Back Alley entrance to find the Velvet Room. Elizabeth is a little to the left of the door. Inside the alley, Fountain Square is behind you. The list, right stick, route pings and sonar count the distance the game moves you during the fade, so the door gets closer in one step. From the spot where you return to the square, use the stick or list to hear the door beyond the default 10-meter sonar range.
- The wall tones are a compass: north, east, south and west, reaching as far as the Wall tone range setting (5 m by default). All four sound while you move, the wall behind you too; standing still, they sound with Wall tones on Continuous.
- Points of interest give compass directions ("north-east"), and the right stick scans (see On a controller).

Conversations, story scenes, menus and battles keep the game's own camera and sound.

## Sounds

- **Wall tones:** four looping tones for how close walls are: ahead and behind (centered, different pitches), right and left. Louder is closer; silence is open space. By default they play only while you move (the stick, the keys or the auto-walk, even pushing into a wall) and are quiet while you stand still; set Wall tones to Continuous to hear them all the time. Each measures how far you could actually go that way, so a wall you would slide along stays quiet.
- **Sonar:** every point of interest in range (10 m by default), and every event however far, repeats its own sound from where it is, faster and louder as you get closer. In New mode, the rhythm speeds up most in the last few meters, from about twice a second at 10 m to nearly three times a second at 5 m and about seven times a second at 2 m or closer. Sonar, the list and the right stick measure to the nearest edge of a doorway, counter or other interaction area. For a person, that’s the edge of the area where you can talk to them. Inside the area you hear the sound in the center at the quickest rhythm. Sounds play whole, overlapping when fast. Exits, including doors, use Grim Dark's dungeon entrance sound. The Exits setting also controls the stairway sound. Objects, events and Twilight Fragments use Grim Dark's interactable, ruined shrine and loot sounds. People whistle "yoo-hoo" and shops sound like a till. Directions follow the camera (or north, in top-down mode). In a crowd, you hear every point in range for the categories you have enabled, including each person and shop. In New mode, each point starts partway through its first beat, so you may take a step before you hear a new point. Matching sounds stay at least 40 milliseconds apart. Within 2.5 m of a point, more distant sonar sounds get gradually quieter as you approach it. Things on another floor or past a closed door are left out until you can reach them. Stairs to another floor of the same place (the Strip Mall, Paulownia Mall, Club Escapade, and the tunnels between the underground base's levels) have their own sound: four wooden knocks climbing like rungs, from where you step onto the stairs (walk at it and you are on them; on the stairs it stays a couple of metres ahead, round their turns), at the same quickening rhythm as everything else. The sonar is silent in menus, conversations, story scenes and battles.
- **Focus ping:** whenever something is focused (chosen in the list with the bracket keys, Comma or a number key, said again with Shift+Semicolon, or found with the right stick), Grim Dark's route ping plays once from where it is: one sound when you can see it and walk straight there, another when the way goes round something, and a third when there is no way from here (another floor, or behind a closed door). By default, when the right stick finds a point you can already hear, its sound continues through the route ping. For a quiet point or in Classic mode, the stick starts its sound after the ping, even with sonar off.
- **Shadow sound:** in Tartarus, the nearest Shadow within 30 m snarls steadily from where it is, louder as it gets closer and higher while it hunts you. Its facing changes the sound, not its pitch: bright when it faces you, duller as it turns away, and once you are behind it (more than 90 degrees off its front, where a strike brings the advantage) muffled and wobbling. Follow the wobble to sneak up on it. The game's own sound tells you when one notices you; a soft falling note means it lost you. Within 4 m you also hear whether it has its back turned or is facing you, followed by any ailment.
- **Strike reach:** while a Shadow is inside your strike's reach (the game's own hit area: the moment any of the Shadow's body touches it), a quick steel ring repeats in the middle of your head: attack now and it connects. With Strike assist on, this counts every side, since the assist turns you to the Shadow as you swing: a Shadow closing in from behind rings as soon as a strike would reach it. When you are also behind it, a glassy upward tick plays instead: the strike gives the advantage. A breakable object rings the same way.
- **Shadow sight:** in Tartarus, each nearby Shadow's sight is a zone on the ground, and it sizzles from its edge nearest you, heard from where that edge is. While the edge is within the Shadow sight range (10 m by default) it plays all the time, louder and higher by an even step for every metre nearer, loudest at the edge, so you hear it close in or fall away as you walk; step over it and the Shadow notices you. The three nearest zones sound at once. The zone is the game's own: how far and how wide each Shadow sees for its mood (an angry one sees farther, but only to its front), the wider sight it has while you dash (holding Shift), so the edge audibly pulls back when you slow to a run, and the walls that block its view, which cut the zone. Turning moves it too: walk round a Shadow and you hear its sight swing with it. While you stand where a Shadow would see you but a wall blocks its view, a muffled hum plays: step out past the corner and it sees you. Only Shadows that are wandering, and so looking, are heard: one chasing you already knows where you are. Nothing sounds while Fuuka's Jamming hides you. The sounds are Grim Dark's harmful-ground sounds (its sizzle, and its "standing in it" bed, played muffled).
- **Strike assist:** in Tartarus, when you attack with a Shadow close enough that your strike would reach it if you faced it, from any side, you turn to face it as the swing starts. Your reach stays the same: it only aims. A Shadow hunting you comes first, then the nearest. With no Shadow in reach it turns you to the nearest breakable object your strike would reach, and the ring counts every side for those too.

Placed sounds shift in your ears as you walk or turn. You hear them to the left or right by the volume and timing at each ear. Sounds behind you are darker. By default, sonar and the Shadow growl get louder as you approach, with about half the signal level at 10 meters and a third at 30 meters compared with right beside you. In Classic mode, sonar reaches half volume at about 3 meters and a quarter at 9 meters. Shadow warnings stay the same in both modes.

## Known limits

See [KNOWN_ISSUES.md](KNOWN_ISSUES.md) for translation and screen reader testing, how speech and pausing work, and what to do if a game update affects Arcana.

## Reporting bugs

Please open an issue at https://github.com/ChipsAhoiMcCoy/arcana/issues with:

- What you did, what you heard, and what you expected.
- Your screen reader, and keyboard or controller.
- The log, `%LOCALAPPDATA%\Arcana\arcana.log` (after a restart, the previous session is `arcana.last-play.log`). It holds what the mod spoke, including story text, and may show your Windows user name, so look it over before sharing.

## Credits

Arcana builds on Grim Dark by Austin Hicks and Dark Vision by Bradley Renshaw. It uses Prism, Steam Audio, Microsoft Detours and miniaudio. The movie narrator is the Kokoro voice model's af_heart voice. Thanks to the Persona 3 Reload modding community. See [CREDITS.md](CREDITS.md) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

The mod's code is under the zlib license ([LICENSE](LICENSE)). Parts from other projects keep their own licenses, listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). The license covers the mod only, not the game.
