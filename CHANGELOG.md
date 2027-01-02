# Changelog

## Unreleased

- The [player guide](README.md#player-guide) now links directly to controls, settings and gameplay topics. The first-run instructions cover finding a door with the keyboard or gamepad and learning the sound cues.
- The guide now explains which sounds you hear with sonar off, where to adjust route ping volume and how to use compass directions. It also clarifies gamepad shortcuts, quest controls and the separate Theurgies setting.

## 0.15.0

Arcana's first full release supports the main story and Episode Aigis, keyboard and gamepad play, and all 13 of the game's text languages.

### Controls and navigation

- Press F1 or hold both triggers and press Menu to browse the controls for the current screen. Release the triggers and use Up and Down or the D-pad to hear one control at a time. Enter or A repeats it. Escape or B takes you back without moving your selection. Shift+F1 still reads all the mod's keys at once.
- Open quick travel with M to hear how many Social Links, Linked Episodes and requests are near each stop. When several hallways share a floor, each marker goes to the closest stop.
- The town map announces the types of markers at each destination. Press F or controller X for Town Info to hear the names and status of Social Links or the shops and places in the Facility Guide, in the order shown. Request targets stay unnamed. The Town map areas setting is gone from F2.
- Sonar has two choices, On and Off. Your on or off preference carries over when you update. Press F3 or hold both triggers and press R3 to switch. Route pings and right-stick scanning still work with sonar off.
- At Naganaki Shrine, look for Monetary Offering under Shops on 6. It moved from Objects on 2 and now uses the shop sonar sound.

### Dialogue and Social Links

- When you form a Social Link or reach MAX, your screen reader reads the poem in the game's text language. The game's narration still plays in your chosen voice language. Press Space, Enter or controller A to advance one passage. Backslash or both triggers and X repeats it. With Auto on, the passages follow the narration.
- Ordinary dialogue choices open and close at your Menu animation speed so you can confirm sooner. Dialogue boxes, voices, scenes and Social Link rank cards keep their usual pace with Auto on or off.
- When two answers appear side by side, you hear the first answer as soon as the game accepts a choice. Previously, confirming during the opening animation could leave you waiting in silence.

### Audio description

- On the title menu, press Semicolon or hold both triggers and press B (Circle on PlayStation) to hear the current artwork described without moving your selection. This works in the main story and Episode Aigis, even with 3D scenes off.
- During dialogue, press Semicolon or both triggers and B to describe the speaker, then press again on the same line to hear the setting. Arcana recognizes 21 more interiors, including Hagakure Ramen. If it can't identify the place, it no longer repeats an earlier scene action. Automatic scene descriptions are unchanged.
- All 41 story cut-ins describe facial expressions without the “Close-up” introduction. In Episode Aigis, the descriptions address you directly when your face appears. To skip these descriptions, turn off Story cut-ins under Audio description in F2. They are on by default.
- Two choices near the end of the main story no longer cut off the narrator. The ending and credits have clearer descriptions of gestures, portraits and scenes. The English narrator also pronounces several names more accurately.

### Saves and New Game Plus

- Save and Load now say “New Game Plus” and read the full slot details for a playthrough already underway. You also hear the full details for Episode Aigis saves with completion badges. In some languages, the wording for a completed save used to sound like a command to delete data.
- When you load clear data, Arcana announces the difficulty menu, the highlighted difficulty and its description. Reviewing a difficulty reads its combat description once, followed by the rules for changing difficulty.
- If you decline the final Merciless prompt, focus returns to the difficulty list so you can choose again.

### For developers

- The development launcher now checks for player sessions across all ports before starting the game. This prevents a background game from receiving the player's controller input while sharing the same saves.

## 0.14.0

### Sonar and navigation

- In F2 under Sonar, choose Off, Classic or New. If sonar was on, you'll hear New after updating. If it was off, it stays off. Press F3 or hold both triggers and press R3 to turn sonar off or bring back the last mode you used.
- New mode uses Grim Dark's rhythm. At 10 meters you hear about two pings a second. At 2 meters or closer you hear about seven. Nearby points start at different times so you can pick them out. Distant points are louder and fade more gently when you walk close to something else.
- In New mode, tilt the right stick toward a point you can already hear. Its sound keeps the same beat through the route ping and when you let go. Other sonar points go quiet while you hold the stick. Choose Classic for the timing, volume and right-stick behavior of Arcana 0.13.0.
- Shadow growls and the sound at the edge of a Shadow's sight are easier to hear. Both keep playing while you focus on a point with the list or right stick, in either sonar mode.
- The right stick now gives the same clues as the object list, including what you see in a mirror and whether a Social Link is ready to rank up.
- Auto-walk continues through the Back Alley fade in Paulownia Mall. You can walk from Fountain Square to Elizabeth or the Velvet Room and back to the shops without choosing your destination again during the crossing. Directions and distances follow the alley entrance when it moves for an event.
- In Tartarus, auto-walk to “Head Up” finds the front steps when the route to the staircase ends at a side wall. Auto-walk stops when an encounter takes control and ignores requests while you're crossing a Monad door.
- Arcana prepares field sounds before you start exploring and reuses its index of game objects to reduce work during play.

### Audio description

- With 3D scenes enabled, Arcana describes each of the four title screen designs across the main story and Episode Aigis once. Press Backslash or both triggers and X to hear it again. Press Enter, Space or A to continue to “Press any button”.
- On a new installation, 3D scenes now default to Suppress repeated descriptions. This includes Theurgies. Updating keeps your saved choice.
- Area descriptions use landmarks such as entrances and stairs so you can follow them from anywhere in the room. The Velvet Room and several other locations have more detail in all supported languages.
- While a portrait is on screen, press Semicolon or hold both triggers and press B to describe the speaker. Press again on the same line to hear the setting, even when your character is out of view. This works in the Velvet Room and during seasonal events. The description and status keys also identify bedrooms during scenes instead of giving your previous location.
- All ten ranks of the Devil Social Link now have scene descriptions. The descriptions for ranks 1 and 10 now place you at the correct fountain.
- In one late-game battle, Semicolon or both triggers and B describes the boss's current form. Press again on the same target to hear your surroundings. A story reveal also has its own description, and you can ask about the character's appearance during the conversation.
- Corrected facial expressions, gestures and positions in nine movies and two 3D scenes, including extended descriptions for two movies.

### Speech and menus

- Press Backslash or hold both triggers and press X to repeat a new Characteristic or Theurgy card. Reviewing a tutorial now includes the page number. In a menu you hear the focused item even if someone is talking in the background. With no window or menu open, you hear the last message or card.
- “Next” waits for short vocal reactions to finish, even when the voice starts after the text appears. Turning Auto off while someone is speaking keeps the end cue for that line.
- Notices such as “You can now fuse…” say “Next” or play your chosen sound when you can press OK, even with Auto on.
- Arcana reads the written gatekeeper and Monad warnings when the navigator's voice clip says something different.
- Arcana always names each emoji in mail and dialogue, including repeats. The Read emoji setting has been removed.
- Slash leaves out unread mail when you can't open the phone. You hear each pickup once, even if the game redraws the notice as it slides into view.
- Gear with the same name can have different effects. Equip, Stats, item lists and shops now read the effect of the actual piece, including HP bonuses in Episode Aigis.
- Pressing Tab while Persona or another camp submenu opens no longer closes camp.

### Battle

- Spirit Drain and Soul Drain announce how much SP the target lost and how much the caster recovered. The casting cost stays out of the hit announcement. You also hear “Drain” when the attacker absorbs a reflected hit.
- Full Analysis reads the affinities and then the navigator's remaining SP.
- In battle submenus, hold both triggers and use the D-pad to check party members or A to hear the navigator's SP. The cursor stays in place even if you release the triggers first.

## 0.13.0

### Added

- Turn on Extended movie descriptions in F2 under Audio description for more detail at 342 moments across 28 movies in the main story and Episode Aigis. Leave Movies on. The soundtrack fades out and the movie pauses while your screen reader describes the action. The regular descriptions are still the default.
- During an extended description, press Backslash (both triggers and X) to hear it again. Enter, Space or controller A plays the same continue sound as in a 3D scene and fades the movie back in. The game's Auto can continue for you. The new descriptions are available in all supported languages.
- In camp and battle, filter Items by Recovery, Damage, Ailments, Support, Protection or Other. Tab and Shift+Tab cycle through the filters and All Items. Page Down or a tap of RT moves forward. Page Up or a tap of LT goes back. Each filter remembers your place, even when you back out of choosing a target.
- Hold both triggers and turn the right stick to choose what to scan for. A tick means there are targets. A buzzer and “empty” mean there are none. Release the triggers with the stick still tilted to hear a target right away. Up or up-left selects All. Each new map starts on All. The D-pad list and background sonar keep their own settings.
- In F2 under Volume, choose an Output device for Arcana's sounds and recorded movie descriptions. The game and your screen reader keep their own outputs. Arcana remembers your device and uses the Windows default if it's unavailable.
- In F2 under Sonar, open Sonar volumes with Space, Enter or controller A. Adjust and preview Exits, NPCs, Shops, Objects, Events, Twilight Fragments and Stairs separately. Each starts at 100 percent of your existing Sonar volume. Set one to zero to silence it while keeping the route ping.
- Arcana names each emoji in mail and dialogue, including repeats. To skip them, turn off Read emoji under Dialogue in F2. Emoji in messages such as the Game Parade newsletter used to be read as “a key”.
- The list, right stick and nearby Shadow warnings tell you when a roaming Shadow is Enraged, Confused, Afraid or Distressed.
- Inside a Monad Passage, press 3 for Events to find the unbeaten boss in your section. Arcana calls it “Large Shadow”.

### Changed

- Doors and exits now share key 1, the Exits sound, the sonar switch and the Sound test entry. This includes the Velvet Room in both stories and Monad doors. The Police Station stays under Shops on 6. Key 7 is free. The list, key help and sonar settings now call People “NPCs”. You still use 5.
- Sonar plays every point in range in the categories you have on. The old limits of four sounds overall and two of a kind could leave out nearby people and shops. Matching sounds start slightly apart so you can hear each one.
- Sonar, the list and the right stick measure to the nearest edge of a doorway, counter or the area where you can talk to someone. Sonar stops at the exact range you set, even if the list rounds a longer distance down. Events and selected-only guidance still sound at any distance.
- Walking from one person or object to another interrupts the old prompt so you hear the current one right away. When Shift+Period or RT on a right-stick target activates it for you, Arcana skips the extra “Talk” or “Check”. Walking there without using it still reads the prompt.
- Trigger delay under Controls and help now applies to game actions and Arcana shortcuts alike. The default is 50 milliseconds. Choose Off, 25, 50, 75, 100 or 150 milliseconds. Quick taps act on release.
- Left and Right on the keyboard or D-pad jump several entries at a time in the Tartarus terminal, camp Items, gear lists and dialogue log. You hear the destination once. Jumps stop at the ends and stay inside the current filter.
- Item filters skip effects that match everything or nothing. When there's no way to narrow the list, as with Skill Cards, Arcana skips “All Items”, the filter shortcuts and their F1 hints. Changing filters plays the selection tone even if the same item stays highlighted.
- Battle results now distinguish “Null”, “Repel” and “Drain” for each target. After “Repel” you hear what happened to the attacker. You hear “Drain” even if the target already has full HP.
- The regular movie descriptions in both stories cover more quick actions, reactions and flashbacks. Several descriptions and their timing have been corrected. The English narrator now says Aigis as “EYE-giss” and pronounces several other names more like the English cast.

### Fixed

- The right stick can pick out targets close together or directly behind one another, including points you can hear beyond the list's range. Turn slowly to hear each one. Their sounds still come from their actual positions.
- The camera stays facing north when you move sideways or return from a menu. Entering a dungeon from a rotated map keeps movement, sound and compass directions aligned with the dungeon map.
- At the Back Alley entrance in Paulownia Mall, the Velvet Room sounds straight ahead as you face north, with Elizabeth just to the left. The list, right stick, sonar and route pings agree on direction and account for the distance you travel during the fade in either direction.
- In Monad Passages, the list, right stick and sonar follow your current section. Exits beyond a closed door could give a “No path” sound. The prompts now say “Enter Door” and “Exit Door” without an extra “Check”.
- Auto-walk can approach Tartarus stairs from the front when the route to the center stops at a wall.
- At Be Blue V in either story, the highlighted skill matches what Arcana reads even past the sixth entry. Physical skills announce their names and HP costs, and when you choose one, Arcana reads the list of skills you can replace.
- Persona status, Stats, skill replacement, relearning and fusion inheritance read the HP or SP cost for the character using the skill, including cost reductions. A skill card in your inventory still gives the base cost until you choose a Persona.
- The online board showing what other players did today opens at your Menu animation speed. Pressing Escape, C or B as it opens closes it as soon as the game allows. On either online screen, Up or Down tells you when you're waiting for other players' data.
- Loading a save announces the full location once. You could hear “Iwatodai Dorm” followed by “Iwatodai Dorm, Lounge”.
- “New mail” waits until you can open your messages. If you've already read the message by then, Arcana skips the announcement.
- In Tartarus, speech and the log credit Fuuka for her floor announcements and a remark after battle. Some still said Mitsuru after the last update.
- Both scene descriptions for walks with Koromaru name the teammate who joins you. They always said Aigis before. With Suppress repeated descriptions on, you still hear the first walk with each teammate.

## 0.12.0

### Added

- Every outfit has a description: what it looks like, written from the game's own model of that member wearing it, read after the outfit's own line wherever it is listed (Equip, the item list, a shop) and by the description key (Semicolon) on an outfit in the Equip menu, the one worn in the Outfit slot included.
- The description key works while a newly fused Persona speaks to you, before its page opens: it describes that Persona. It said you were not in a field.

### Changed

- Fuuka's support skills in Tartarus (N) are read first: her line, then the skill under the cursor, then only her SP. The whole party's HP and SP came first and was long to sit through every time; Shift+Apostrophe still reads it.
- The opening movie no longer says "Opening movie. Press any button to skip." as it starts: it cut off the movie's audio description. The review key still says it, and F1 its key.
- Speech is cut off less. A line the game brings up by itself (a notice such as the Persona stock increase after a battle, a screen it opens such as Shuffle Time or a new skill over the victory screen, the date changing, a Social Link card, an item you received, the All-Out Attack prompt, the date screen, the prompt of something you can interact with as you walk up to it, auto-walk saying it is stuck partway) now waits for what is being said to finish, unless you pressed a key or button since that was said. Moving through a menu and opening one yourself still cut off speech at once. A level-up, a scene's description and a cut-in are cut off only by a button or key press, not by pulling a trigger. Opening the controller's mod layer (both triggers) does not count as a press, and the points of interest it names in the field wait for a description being read to finish (a button in the layer still cuts it off), and walking does not either, with the stick or with the movement keys: a Shadow's callout is no longer cut off by the prompt of something you walk past.
- The movie narrator says a few more words right: Aigis is "EE-jis", not "AY-giz", and says it the same way every time (it slipped to "EE-juh" in some lines); Takaya keeps all three syllables (it came out "ta-KAI"); Fuuka is "FOO-kah", Chidori "chi-DOH-ree", Natsuki "nah-TSOO-kee" and Metis "MAY-tis" every time; Tartarus is "TAR-tuh-rus", not "TAR-dar-ris"; "bows" meaning bending forward rhymes with cows; and "tears" meaning rips ("tears through the hall") is no longer said like crying.
- The movie narrator speaks at one steady pace. A description that was a little long for its pause between lines used to be said up to a tenth faster, so the pace changed from line to line; the 134 descriptions that did not fit are now worded a little shorter instead, in every language.

### Fixed

- With Read voiced exploring lines on, Fuuka's floor callouts in Tartarus (a rare treasure chest, a rare Shadow, strong enemies, darkness, a locked door) were read as Mitsuru's: the game's own message file names Mitsuru for them. They are read as Fuuka's.
- The new game's first walk no longer lists a later boss fight's marker under Events at Iwatodai Station: the game only uses that spot as the way out during that walk.
- A story character met before they have introduced themselves is listed as the game names them on screen, not by the name they give later.
- Auto-walk to a teleporter in Tartarus (the entrance hall's, and the ones on its floors) arrives instead of saying the way is cut off or the sonar calling it unreachable.
- Auto-walk to a teleporter you stand in front of walks straight in through its opening. From the spot you arrive at in the entrance hall it went round behind the teleporter and came back round to the front; the sonar's route ping called the way to it "path" instead of "straight".
- A new Theurgy card (leaving the Velvet Room, or after a story scene) reads only the Theurgies you just gained. It first read one you already knew as new, such as Cadenza, before the real one.
- Auto-walk to a floor's stairs when a missing person stands on or beside them (or anything else the navigation map routes around) walks on up the steps into the stairs instead of stopping short or calling them cut off.

## 0.11.0

### Changed

- A floor's guardian is called Gatekeeper in the Shadows list. It was called a plain Shadow.
- Episode Aigis: the Vermillion Clock is listed with the shops: it trades for skill cards.
- Theurgies follow "Suppress repeated descriptions" (the 3D scenes setting under Audio description): with it chosen, a Theurgy's description is read the first time only, and a Theurgy you have heard described plays at once. It used to wait for its description every time.

### Added

- Episode Aigis: audio descriptions for its 3D scenes: the story scenes, the hangouts, the dungeon's scenes and its battle scenes. Story scenes and a boss's entrance wait in the description box until you press Enter, as in the main story; the quick moments inside a battle are read over the fight. Its Theurgies are described from real battles.
- Episode Aigis: the people and bosses you fight there have looks for the description key, as Shadows do.
- The status key (Slash) on a floor of Tartarus or of Episode Aigis' dungeon names the Major Arcana cards you have taken in Shuffle Time since you went in ("Arcana Burst: Fool, Justice"). The game shows them only as icons in Shuffle Time's Arcana Burst gauge, and in Episode Aigis several of their effects last until you stop exploring.
- In a battle's Theurgy list, F (X on a controller) opens the member's Personality page, and the mod now reads it: what fills their Theurgy gauge and their Combat Characteristic. It used to go silent.
- Orgia Mode and its Overheat are announced as they start and end ("Aigis enters Orgia Mode", "Aigis overheats", "Aigis is no longer overheated"), as ailments are. Only the "can't move" banner was read, and nothing said when the Overheat ended.
- A plain attack by a member acting on their own (Orgia Mode's turns, a member on orders) is named ("Aigis: Attack"). Only the target's damage was read, so nothing said who struck; skills already said it.
- The victory screen says when its EXP holds a bonus, as its "EXP & BONUS" heading marks ("with the Theurgy bonus"), and says "No items obtained" when the game shows that.
- Shuffle Time says "new" on a Persona card the game marks NEW: a Persona you neither carry nor have registered.

### Fixed

- The compendium's registered-only filter (Tab, Y on a controller) says "Registered only" or "All Personas" and the first row, as a new sort does. It read the whole compendium title again, with the filter in the middle of it.
- A shop's sell list no longer reads its title again when you sell the last of an item: it says the row the cursor lands on.
- Episode Aigis: the status key during a battle on a floor of its dungeon (its results screen included) names the floor, not "Unknown area".
- Episode Aigis: auto-walk to the stairs on its dungeon floors no longer says there is no path when approached head-on, and a walk pressed against a breakable object finds its way around it instead of stopping as stuck.
- The ending's credits: the review key no longer reads the layout codes at their start ("Start, 20, 1"), the credits stop being reported once they end, and on a later playthrough, where Enter pauses them and Tab skips them, the pause is announced.
- The description key on a boss whose battle moves into a new form (an optional boss, and some of Episode Aigis's) reads its look in every form; it went silent after the first.
- Episode Aigis: on a floor of its dungeon, F1 names Auto-Recover and the navigator's support skills for "the dungeon", not for Tartarus.
- Episode Aigis: floors of its dungeon are named as the game's banner shows them, the block's name and the basement counted from the block's door ("basement 1"), where they read as "floor" and the dungeon's own count.
- Episode Aigis: its dorm and Paulownia Mall are named on arrival and by the status key (they read as an unknown area).
- Auto-walk: a target standing just in front of another exit (a person before a door) is reached; the walk side-stepped between the two until "Stuck".
- A thing behind a closed door is left out of the lists even where the walkable floor ends at the door, rather than being listed as close by.
- A boss whose HP the game puts back after your hits (a story fight that holds the boss at a mark until its next scene) no longer reads as "19 damage, 29 damage, healed 48, 48 damage in all": the damage comes first, then the boss's name with "healed 48", since the healing is not your doing. A single hit there is no longer said twice.
- Episode Aigis: where the game hides the date ("?/?"), the status key and the date announcements now say "Date unknown" instead of a date the game does not show. Its dates never add a moon or a full-moon countdown, since the game shows neither there.
- Episode Aigis: help texts (skills, Personas, items, Theurgies, Shuffle Time, requests) are read from its own message files. They came from the main story's copies.
- Episode Aigis: tutorial pictures have descriptions of their own. Most share a main-story picture's file name and were given that picture's description.
- Episode Aigis: a game over reads its own poem.
- A retry after a game over ("I can't die yet") says "Party fully restored" once. It read a separate "healed" line for each member.
- Episode Aigis: in the Velvet Room's Compendium, X switches between its own Compendium and the one carried over from the main story, which the game tells apart only by colour. The carried-over one is now named when you switch to it, and the key help mentions the switch.
- Save rows read Episode Aigis's name without a stray space after it, and the difficulty on a save row or in the New Game list is the game's own name in its language (Episode Aigis's highest is Heartless).
- Episode Aigis: on its dungeon's floors the points of interest work as they do in Tartarus. Exits and a floor's guardian are listed from anywhere on the floor, a block's last door and the arena's entrance are listed as exits (they were things), and a boss you meet by walking into its chamber is listed as a Large Shadow until it is beaten.
- Episode Aigis: Aigis attacks from range, and the mod now knows it. A Shadow's sight warning counts her shots (a Shadow notices a shot that lands near it, or her from farther while she shoots), and the strike-reach ring sounds when the Shadow she has locked on to is within her shot's reach. It used to sound only within arm's reach, so a shot from several meters started a battle with no warning.
- Episode Aigis: after a battle that adds a Major Arcana card to Shuffle Time, the victory screen no longer reads its page again between the card's notice and the tutorial that follows it.
- Episode Aigis: the party status, HP and SP news, the camp's Stats page and the battle's Persona details now know its party and its leader. They found no party at all, because its two newest members were outside the range of characters the mod read.
- Episode Aigis: its 3D scenes no longer get descriptions written for main-story scenes that share their internal name (the Velvet Room's fusions, a few dungeon moments). Those descriptions told of other scenes; Episode Aigis's own replace them.
- Walking to something in a part of the map no walkway joins to yours now says "No path" at once. A Monad Passage in Tartarus is in sections joined only by its doors: from its lower corridor, the treasure chests and the other Proceed Onward are in a section above, with nothing between. The walk used to go as near as it could and then push into the wall until it said "Stuck, stopping". The sonar's route sound already called these unreachable; the walk now agrees with it. Things off the walkable floor that you can still reach, such as stairs and shops up a staircase, are walked to as before.

## 0.10.1

### Changed

- With the game's Auto on and your screen reader reading a 3D scene's descriptions, a description box now goes on after about the time a screen reader takes to read it (2 seconds, or 0.06 seconds per character for a longer one). It used to wait as long as the game's Auto waits on a page without a voice, an eighth of a second per character, so a long description sat in silence for several seconds after it was read, which sounded as if Auto had stopped.

- Many animated movies say more. Their descriptions used to stay clear of every line the movie marks for subtitles, even where the English subtitle is empty: a laugh, a gasp, a cheer, a name called out. Now only a line with English subtitle text is kept clear, the same lines a deaf player is given; the rest still plays under the narrator, a little quieter. With that room, 18 movies gain about 50 descriptions in all (the island trip's beach goes from four to eight), and many existing ones are fuller or better placed. The movie with the recorded message now leaves every subtitled line of it clear: three short descriptions that ran over its words are gone.

- Descriptions of scenes played in the game's 3D engine (story scenes, a battle's own scenes, Theurgies) are read by your screen reader only. The narrator's voice is kept for the animated movies, whose descriptions are timed between spoken lines. The thousands of narrated 3D scene clips were too many to check by ear one by one, so mispronounced or badly read lines slipped through, and they made up most of the mod's size. "3D scenes read by" and "Faster narrator in 3D scenes" are gone from the mod settings, and Theurgies is now on or off. The mod's download is about 130 MB smaller.

- The movie narrator says names and a few words better. "Boy" came out close to "bore" or "buy"; it is now "boy". Akihiko, Ikutsuki and a few other names the narrator read as English words now sound closer to Japanese, and Fuuka is "Foo-ka" again, not "Fook-a".

- A skill card now reads its skill the way the battle and Skill menus do, with what it costs: Maragi's card says "Deals weak Fire damage to all foes. 8 SP" where it used to give the card's shorter line, which leaves out how strong the skill is. This is in the Item menu, shops and other item lists, and on a skill card in Shuffle Time.

### Fixed

- When a Persona's eight skill slots are full and you choose one to forget, each slot now says what its skill does, after its cost and slot number. It used to say only the skill's name.
- A Theurgy's description no longer silences the battle. While it was up, the game's music and sounds were paused along with the held Theurgy. The Theurgy now waits before it starts instead: the battle's music plays on under the description, and the Theurgy's cries, effects and music all begin together when you press Enter, in step with the picture.
- "New mail" is no longer said where the game won't let you open your mail (in the command room before an operation, say). It is said once you can open it.
- A question with choices right after it (a shopkeeper's "Will that be all?" as you leave) no longer says "Next" (or plays the end sound) just before the choices come up.
- Walking to someone or something while standing right beside an exit you are not going to (the dorm's front door, say) no longer says "Stuck, stopping" at once, whichever way the walk wanted to go. It now walks off, and still keeps out of that exit.
- Walking to someone standing on a slope (Yukari on the beach, say) no longer stops just out of reach of talking to them. The walk now goes round to the side they can be talked to from, and stops once their Talk prompt is up.
- Walking past two people standing side by side (Yukari and Fuuka on the beach, say) no longer circles round them for half a minute. The walk now steps round them once, on the side its way really goes on from.

## 0.10.0

### Added

- New: Slower Shadow reactions (F2, Tartarus, on by default). A Shadow that spots you waits a full second before it chases you, or before a rare Shadow runs away, which gives you a little longer to strike first. The game's own wait is 0.8 seconds, and half a second for a rare Shadow. Turn it off for the game's pace.

- New: Read voiced exploring lines (F2, Dialogue, off by default). Fuuka's and the party's voiced lines while you explore, in Tartarus and on the full moon operations, are read aloud as well as voiced, whatever Voiced dialogue says. Useful if you play with the Japanese voices and want the English text.

### Changed

- Every animated movie's audio description is rewritten from scratch, from frames at two a second. What is on screen is said plainly, violence, injuries and nudity included, where some movies had softened or skipped it, and long stretches that had little or nothing now follow the pictures shot by shot. Your character is "you" in every description, never "the hero". A projected video that is talk from start to finish, which had one description, now gets a few short ones said over the dialogue; a recorded message watched on a laptop stays undescribed, so nothing covers its words.
- The looks of Personas and Shadows, the dialogue portraits, the Social Link pictures and the area descriptions say what is there and no longer add an opinion: no closing mood line, no "it looks ferocious", no guess at what a face or pose means. Your own portrait is "you" too, and so are the tutorial pictures.
- Those looks, portraits and Social Link pictures were checked again against the game's art, and about 230 of them corrected. Revealing and nude designs now say plainly, part by part, what is covered and what is bare, where each neckline, slit or hem ends, and whether any detail is drawn or the body is smooth; swimsuits and towels say what they cover. Wrong details are fixed (a whip that was called a rapier, swords held that really lie at the feet, hair said to cover what it hangs beside), and labels such as "goddess", "queen" or "warrior" are gone in favour of what is seen. The first-summon descriptions no longer name the Persona or guess at the mood. Theurgies describe each Persona in its real colours rather than the scene's coloured light, and agree with its look. The boss entrances lose their closing verdicts and match what is on screen (bare feet, not boots; a skirt that covers rather than spreads open), and the looks of the four human enemies were checked against their battle scenes.
- Theurgies are described before they play, like a boss's entrance: the Theurgy waits on its first moment, picture and sound, while one full description tells everything it is about to show, from the first pose to the last hit; Enter, Space or A then plays it, undescribed. Every Theurgy's description is rewritten for this, much fuller than the few short lines that used to be squeezed in over the action and the shouts.
- The animated movies' narrator speaks a quarter faster, and every main-story movie's description is rewritten to use the room that leaves: about a quarter more detail, told as flowing sentences that follow the action instead of short lists of what is on screen. The opening song, Tartarus rising from the school and Mitsuru's story of the accident were the sparsest and gain the most. Episode Aigis's movies keep their descriptions, at the new pace.
- Every changed and new line is translated again into all 12 other languages, so nothing falls back to English.

### Fixed

- A 3D scene's description box acts more like a message window. With the game's Auto on and your screen reader reading the descriptions, Auto now waits as long as the game's Auto waits on a page without a voice of the same length (2 seconds, or an eighth of a second per character for a longer one) before the scene goes on. It used to go on at once, so the next line cut the description off. Backslash reads the box's description again (it said "No message"), F1 names its key, and pressing Enter, Space or A stops the screen reader's reading as it does in a message window.

- While a Theurgy's description is up, its cries and sound effects wait with the picture. They kept playing under the held Theurgy, so they ran ahead of it once it played. A boss entrance's description holds its voices and sounds the same way.
- An ailment that lands through a resistance is said as one line: "Colton resists but is charmed". A Persona with a skill such as Resist Charm only lowers the odds, so the game shows RESIST and the ailment can still land; this was read as "Resist on Colton" then "Colton is charmed", which sounded like a contradiction. If the ailment does not land, "Resist on Colton" is said as before.
- The map in Tartarus (M, or LB) is read again: "Where should I go?" and its shortcuts, such as Go to the Next Floor, or "No shortcuts found yet". Once you had used the town map, the mod took every later map for the town map and said nothing on it.
- Lines the game opens with only a short voiced sound (a "Hm?" or a sigh) are read in full again, even with Voiced dialogue set to say the name only. Fuuka's "Did you need something?" when you open her menu in Tartarus, and her "A dead end..." on a border floor, said just her name.
- "Rare Shadow got away" is no longer said after a battle with that rare Shadow (one that ran from the battle was announced again over the Victory screen). Catching it still ends the chase quietly.
- The Combat Characteristic a hangout gives is read for every party member. Once a member knew a Theurgy, the Personality card at the end of their hangout was read as a new Theurgy (the one under the card's cursor) and the characteristic was never said. The Theurgy list's Personality page (F) now reads the member's characteristic after their gauge condition, as the game shows it, and a member's Stats page lists it in their Theurgy section.
- A new Theurgy or Combat Characteristic (the card a Social Link event or the story shows) now gives the "Next" cue once it takes your key. It gave none.
- A new Social Link (and a rank MAX) gives the "Next" cue once its poem takes your key, as well as on the card after it. The poem waited in silence.
- The auto-walk steps round any exit it isn't headed for, and never walks into one. Chasing a Shadow past Tartarus' stairs took you up to the next floor, since walking into the stairs uses them. If there is no way round, it stops short and says "Stuck".
- During the auto-walk the hero now turns to face the way he is going, as he does when you walk him yourself. He kept facing wherever he stood when the walk began and ran sideways or backwards along the path, turning only on arrival.

## 0.9.0

### Changed

- The mod settings are shorter and regrouped. Always dash, Shadow alerts, Shadow sight, Lower pitch behind you and Keep your heading through passages are no longer settings: they are always on. Shadow sight range, Strike assist and Relaxed Reaper rate are in a new Tartarus category, Always advantage is under Battle, and Volume comes after Audio description. The Sound category is gone with its last row. The categories now run Exploring, Sonar, Tartarus, Battle, Dialogue, Audio description, Volume, Controls and help, Language, Updates.
- The missing persons list (the bulletin board in Paulownia Mall and Quest's Missing Persons tab) says each case's deadline, the last day to find them: "Number 3, Yoshimi Miyama, searching, deadline July 6th".
- Menu animation speed is 16 times by default for a new install. A settings file you already have keeps its saved speed.
- The Menu key hints on entry setting is removed: F1 (both triggers + Menu) reads a menu's keys.
- The marks that pop over a character's head (the exclamation mark, the sweat drop, "Zzz") are no longer said, and the Emote marks setting is removed.
- "New mail" no longer comes before the place you arrive in. The game delivers most texts as a new area loads, and the mod said "New mail" right then, before you could move. It is now said with the area's name ("Iwatodai Dorm, Lounge. New mail"), and a text that arrives while you walk around is said once you can move.
- Game over: one press of Space or Enter (A) now ends the poem with the game's pause sound once (it played twice) and goes straight to a short fade. With Menu animation speed on, the fade and the list of what to do open at that speed: the list is read about a third of a second after the press, where it took two seconds.
- The victory screen no longer reads the whole page at once. Each page says the line it lands on with its position ("3394 EXP, 1 of 3", "Level up! Yukari, level 15, 3 of 5"), and the up and down arrows go through the rest: the items, each level up, the hero's HP and SP. A Persona's level-up page says its name and level; the skill it learned and the stats that rose are the lines below.
- A passive skill (one that works by itself, such as Regenerate 1, Resist Fire or Counter) says "passive" where an active skill says its cost: "Regenerate 1, passive". It is said on a Persona's status page (its skills and the ones it learns later, which now give their cost too), a member's page on Stats, learning a skill, fusion inheritance, Be Blue V's relearned skills and the battle skill lists. A skill with a cost is one you use yourself.
- Events (a story scene's trigger, a Gatekeeper, a full moon's Shadow, the objective's mark) sound on the sonar and are in the points of interest list at any distance, past the sonar's range and the list's. The other kinds keep the range you set.
- The number keys' categories are in a new order, with the four Tartarus has first, beside WASD: 1 Exits, 2 Objects, 3 Events, 4 Shadows, 5 People, 6 Shops, 7 Doors. The bracket keys and the controller's D-pad step through the categories in the same order. A number key you moved on the Mod keys page stays with its category.
- New option, Town map areas (F2, Exploring, off by default): the town map names the area of a destination each person is in ("Linked Episode, at Iwatodai Station: Akihiko Sanada" rather than only the destination), and each entrance, on the map and in the list on M, says who is in its area. Off, the map says who is at each destination, as the game's map shows it.
- A battle turn now says whose turn it is and the target, without the member's HP and SP. The party keys (1 to 4, or triggers + D-pad) and Backslash read those whenever you want them. To hear them at every turn again, turn on "HP and SP at each turn" in the new Battle category of the mod settings (F2).
- The Calendar no longer says "Nothing in particular" on days without plans, which was most of them. Each day now gives its date, holiday, moon and part-time jobs, and only days with something planned (a holiday's name, exams, a school event) read the plan. The calendar in your dorm room does the same.
- Menu animation speed now covers Shuffle Time and the victory screen. The cards deal, spin and play their effects faster, and the results pages slide in, move on to the level-ups and close faster, and so do the steps of a Persona learning a skill over them. A card row, a Persona's status page or a results page waiting for your key runs at normal speed. Attacks, skills and the enemies' turns are unchanged.

### Fixed

- New Game from clear data reads the list of what carries over, and which of it always does (the items the game shows in red). Only the notice's first line was said.
- The DLC notices that can come up as a save loads ("New DLC has been detected", "DLC must be installed") are read. Nothing read them before.
- A tutorial's picture is described after the page that shows it: "Picture: Yukari stands in the dorm lounge at night, and a blue smiling speech bubble floats over her head...". The pictures were never described.
- Using an incense from Item says what it raised: "Nekomata: Strength 7, up 1". The game shows the rise on the Persona's page as pictures, and nothing was said.
- A Persona's status page (the camp's Persona list, the Velvet Room, fusion results, battle) ends with a Description section: the Persona's lore, the game's own paragraph ("Incarnations of long-lived cats in Japanese mythology..."). Nothing read it before.
- Sound Output (System, Config, Sound Settings) says your audio device's whole name, "Headphones (USB-C to 3.5mm Headphone Jack Adapter)". It read the game's shortened label, "Headphones (...".
- A shop's question before you buy or sell names the deal: "Is this what you want? Medicine, 2, 1400 yen", "Sell it? Bead, 3, 1500 yen". It said only "Is this what you want?" or "Sell it?".
- The save list numbers each slot as the game does. With Network Functions on, the list starts with the network save, now called "Network save", and the slots after it were each read one number too low.
- Assist (F, or RB) says what the navigator suggests: a list it opens is "Skills, Assist suggests" with the suggested skill focused, and a plain attack is "Assist suggests attacking ...". The list opened on the suggestion with nothing saying so, and a suggested attack was silent.
- An enemy that comes into a battle already under way (a summon, reinforcements, the next wave) is said: "Joining the battle: Maya". It was silent until you came across it on the wheel.
- Tactics in battle says "Escape, already requested" once you have chosen to escape and it is waiting to happen, as the game marks the row. It sounded the same as before you chose it.
- An All-Out Attack's total damage, the number the game shows in the corner, is said: "1234 damage in all". The damage to each enemy was said, but not the total.
- The compendium's Tab filter says itself: "Registered only" when it shows only the Personas you registered, "All Personas" when you turn it off again. The title read the same either way.
- Sorting Elizabeth's requests (X, or RT) says the order: "Sorted by status", "Default order". The list kept your place on the same request, so nothing told you it had been sorted.
- Quest (camp menu) says the tab as you enter each list, so Q and E (LB and RB) name the tab they switch to: "Missing Persons, Number 1, ...". Each request also says its number, the game's No. column: "Bring me a Muscle Drink., Number 1, new, not accepted".
- A request Elizabeth has not offered yet says "Not yet available" in her list and in Quest. It read as "question mark", the game's "???".
- The mail list says "unread" on a text you have not opened yet, as the game shows it with a closed envelope and a brighter row. Before, only a text that had just arrived said "new"; once it was no longer new, nothing told an unopened text from one you had read. A text that was new when you opened the list stays "new" until you open it or close the list; before, the game dropping its NEW mark as the cursor left it made the same text say "new", then "unread" on coming back.
- Closing Config, or any other camp submenu, no longer reads the prompt of what stands behind the menu in the field ("Dorm Register") on its way back to the menu before it.
- In Config, a change that moves other settings (Graphics Quality's preset sets Shadow Quality and the others; Restore defaults; a key that swaps with another) now shows in those settings as soon as you move to them. Shadow Quality said "High" under the Middle preset until you left the page.
- A choice in a conversation ("Let's talk", "Yes" or "No") takes an Enter (A) pressed as soon as its first answer is read. The answers are read while the box is still opening, and the game ignores a confirm until it has opened, so a quick press did nothing and had to be pressed again. The press now waits and goes through once the box takes it.
- A text message whose title is only a picture (some of Maiko's) read as just "Mail 3" in the list and said nothing but her name when opened. The list now says "☆Maiko☆: picture", and opening it reads the message.
- A stat change in battle ("Attack reverted!", "Defense up!", "Accuracy/Evasion reverted!") now says whose it is: "Fleetfooted Cavalry: Attack reverted!" A skill on a whole side says the side ("Party: Attack up!", "Enemies: Defense down!", "Everyone: Ailment susceptibility up!" for Stagnant Air): the game puts only the last target on its banner, so Matarukaja read as "Aigis: Attack up!". A stat change that comes up while the next turn's menu is already open keeps its name too.
- The victory screen no longer starts with every ailment the party still had wearing off ("Junpei is no longer poisoned"): the game clears them as the battle ends.
- The Confuse ailment is called what the game calls it: "Muttering Tiara is confused", "Confused", "is no longer confused" (it was "panics").
- Rebellion and Revolution's raised critical rate is in a unit's buffs, on the target line, the party keys and the details ("Critical rate way up, 2 turns"). The game's own check for Revolution answers yes for anyone without an attack buff, so it is read from where the game keeps it.
- A hit that knocks a unit down or gives it an ailment says its damage first: "Weak, 105 damage, Bronze Dice is down", where the Down came before the damage.
- The target line says when Fire Break and the other Breaks have nullified the target's resistance ("Bronze Dice, 100%, Ice resistance nullified"), as well as an elemental wall and Stagnant Air; only the details had them. The mod now says "nullified" as the game does, where it said "broken".
- Backslash and the details read the right target as a turn opens. For a moment the game holds the new turn's target as a place in the last turn's list, sorted for another camera, so the summary could name another enemy, or the right one with the wrong "1 of 3".
- After a fusion, when Igor offers to change a skill, "Check skills" reads the Persona's page: its name, the change and what the new skill does ("Patra would become Growth 2: Earn 50% EXP..."), then its stats, skills (the changing one says so on its own line: "Patra would become Growth 2"), the skills it learns later and its affinities. Space goes back to his question. The page said nothing before.
- A Persona's "Learns later" list no longer has blank rows (", at level 23"). The game's level-up table also holds a few items there, which were read as skills with no name; only skills are listed now.
- Fusion Search and the compendium say the sort when you change it with Q and E (LB and RB): "Sorted by level", "Sorted by Arcana", and Fusion Search's first, the Personas not in the compendium first. The game keeps your place on the same Persona, so you only heard that Persona again, at its new position, with nothing saying what had changed.
- In the August full moon's underground base, the way on to each deeper level is a point of interest under Exits, with the stairs' sound on the sonar: "Way down to 21 meters", and back up "Way up to 17 meters". Past 17 meters nothing marked the sloping tunnels between the levels; you only heard the new depth once you were there.
- The stairs between the floors of the Iwatodai Strip Mall and Paulownia Mall stay in the list and on the sonar during the periods when the game swaps in its event versions of those places. They were left out then.
- A stairway whose far end is beyond the list's range is listed by where you step onto it, as it is heard.
- A Social Link's page (Camp, Social Link) reads the memo and profiles the game shows, picked the way the game picks them: a reversed link's memo (it was often silent), and the special memo and profiles a link shows when someone close to it has gone missing or been lost. Profiles no longer wait for the game to draw them first.
- The key configuration (System, Config) names every key and button. Many were read as "key code" and a number: the digits, Enter, Backspace, Tab, Caps Lock, the Shift, Ctrl and Alt keys, the numpad, punctuation, the mouse buttons (the Mouse page said "key code 583" for the left button), the keys of non-English keyboard layouts, and almost everything on the Gamepad page (the sticks, the D-pad, the face buttons, the triggers). A row with no key assigned says "no key".
- F1 on the key configuration names its own keys: Q and E (LB and RB) switch between Keyboard, Mouse and Gamepad, left and right switch the category, and F (X) changes a key. It read the other Config pages' keys, which have no device or category to switch and change a setting with left and right.
- F1 in the antique shop's trade list says that Q and E (LB and RB) switch between card and item trades.
- Switching between the Keyboard, Mouse and Gamepad pages of the key configuration says the page ("Mouse, Common") and reads that page's keys. The rows kept the last page's keys, so the Mouse page could read keyboard keys.
- "Insufficient SP!" in battle is said again each time you confirm a skill you cannot pay for. The game keeps showing the one message while it is up and makes no new one, so a second confirm said nothing.
- An ailment wearing off in battle names who and what ("Bestial Wheel is no longer charmed") instead of the game's own "Status ailment recovered!", which says neither. An enemy getting up from a Down is said too ("Bestial Wheel gets back up").
- After talking to Fuuka in Tartarus (whether you used one of her skills, cancelled her list or asked her about the floor), a later choice could begin with the whole party's HP and SP. The party is now read only while her panel is on screen: with her skill list, including when it comes back after you answer "Hold on."
- A Social Link reversing was announced as a rank up, and one recovering from a reversal as a rank up too. The rank card now says "Social Link reversed" or "Social Link restored", as the game's card shows.

## 0.8.1

### Audio description

- Theurgies are described in full. Their descriptions had to fit between the characters' shouts, which in most Theurgies left a few words: Akihiko's Lightning Spike was just "Akihiko lands a lightning punch." The narrator now speaks over the shouts, lowering them, from the scene's first moment, and is done when the scene ends. Every Theurgy's description was rewritten to follow the move as it plays, and Fuuka's Oracle, which had none, has one.
- Theurgy descriptions have their own setting, Theurgies (F2, Audio description): off, narrator's voice or screen reader. They used to follow the Movies setting, so turning them off turned off the movies' descriptions too. It starts at whatever Movies is set to.

### Fixed

- Character voices played far too loud since 0.8.0, in battle, in Tartarus and in story scenes. The new sound dip under scene descriptions reset the game's voice levels to full when the game started, and the game normally keeps voices well below that. The dip now only lowers the game's own levels while a description speaks and puts them back exactly as they were.

## 0.8.0

### Updates
- New: the mod updates itself. As the game starts it asks GitHub whether a newer version is out and, if one is, says so once: "Arcana 0.9.0 is available. F2 opens the mod's settings, where Updates downloads it." In the settings' new Updates category, Enter on the first row downloads it while you keep playing; the download is checked against the checksum GitHub lists for it, and the update installs by itself the next time you start the game ("Updated to Arcana 0.9.0"). If something goes wrong (no connection, a file in use), you hear why and your installed version is left as it was. What's new in (version) reads the release notes. Check at startup (on by default) turns the startup check off; Enter on the first row still checks. This is the first version that can do this, so this update itself is installed by hand as before.

### Field
- A place the game has no name for no longer adds the game's Japanese placeholder to the area: "Fountain Square", not "Fountain Square, 場所不明".
- An objective the game tags "NEW" (one you haven't seen yet) is announced as "New objective: Defeat the large Shadows". The same objective coming back into view after a load or a trip, without the tag, is still "Objective: ...".
- A Tartarus block's Closed Path says "no entry" while the minimap crosses it out, that is while the story keeps it shut and checking it cannot open it yet.
- In the July full moon's hotel, the room doors say what the minimap marks on them: "Room 302, marked on the map" on the rooms to search, and "no entry" on a locked room once you have checked it and on a room whose mirror you have already broken.
- The minimap's "!" is listed wherever it points. When nothing named stands under it, the marker itself is listed under Events as the objective ("Event: Defeat the Shadow on 3F, objective"), so the sonar plays it and the auto-walk goes there; a mark just inside a room marks the room's door. In the July full moon's hotel the mark on each floor was not listed at all.
- The marks that pop over a character's head are said as they appear, in story scenes and in the field: the exclamation and question marks, the sweat drop, the anger mark, "Zzz" and the rest ("Fuuka, awkward", "You, irritated", "Junpei, surprised"). They are pictures with no text, and none was read before; they appear in hundreds of scenes. The new Emote marks setting (Dialogue) turns them off.
- An objective line the game marks with the minimap's "!" icon says so: "Objective: Head to the police station, marked on the map". When the panel lists several steps, the icon shows which one the map's mark is for (the place itself is listed as "objective"); it was not said. A line that gains the icon later is said again with it, and Where am I reads it too.
- Three Twilight Fragments lie at a named thing rather than glowing on their own, and were listed as plain objects: the sword and staff statue in Gekkoukan's entrance, the Printing Room door, and the sign at Naganaki Shrine. Checking one gives its fragment once. They are now listed as "Sword and Staff Statue, Twilight Fragment" and play the fragment's sound on the sonar until you pick the fragment up; then they go back to plain objects.
- The chase through the woods on the second day at Yakushima (7/21, "Go after the girl") can be followed. The girl wasn't listed and the sonar never played her. The game gives her no talk icon (you run into her to start the scene), so the mod took her for scenery. She's now listed under People and Events as the objective, at any distance. Each bend in the trail, where she runs farther ahead, is listed under Events as "Event: Go after the girl" until you reach it, so the auto-walk can follow the winding trail stage by stage. The game has no walking map for that trail, and before this the auto-walk said "Stuck" against the cliff.
- The stairs sonar plays one sound per stairway you can take, not two at once. In the Iwatodai Strip Mall, from the foot of one flight, the flights on the far side of the floor are reached by going up (or down) the near one first, so they were placed on the same spot and the sounds played together. The list had "Stairs to floor 3" twice, and on the west side a "Stairs to floor 1" that really led up. Now only the stairway in front of you is listed and heard there; the far ones come back once you're closer to them.
- The stairs sound comes from the foot of the stairs in more places. Paulownia Mall's stairs up to Mandragora played from a marker 2.5 m over their top, from anywhere in the square, and across a wide floor a stairway could be placed metres to one side of its stairs (4.6 m in Paulownia Mall, 3.3 m short of the Strip Mall's west flight). It now plays a step onto the stairs, as everywhere else.
- The auto-walk takes you down the Strip Mall's east stairs from the second floor. It stopped on the walkway above the bottom of the stairs and said it had arrived.
- The auto-walk gets closer to anything the game's walking map doesn't reach: it walks to the end of that map nearest the target, then heads straight in, instead of heading straight in from where you stand. It also stops quietly when a story scene starts on the way, instead of pushing on and saying "Stuck" over the scene's description.

### Menus
- The camp's System list reads each entry's help line, as the camp menu does: "Rewind, 6 of 7, Go back in time".
- Your page in Stats says each social stat's level and how far it is from the next rank, as the Social Stats view's gauges show: "Academics 4 Smart, 1 point to the next rank".
- A member's page in Stats says what the game shows beside the name: "7698 EXP to next level. Attack type Slash, attack 188, defense 186". The EXP to the next level, the weapon's attack type and the Attack and Defense totals were drawn but not read.
- Gear says its Effect, the special effect the game shows under it: "Accessory: Life Sash, effect +30 HP", "Ballistic Vest, defense 186, effect +Reduce phys dmg (low)", stat bonuses as "Strength +1". This is read in Equip's slot list and gear lists and wherever gear is sold.
- Equip's gear lists say the game's compare arrows: "Onimaru Kunitsuna, attack 125 down, accuracy 90 down" against what the member wears (an equal stat says nothing). Gear and items you haven't looked at yet say "new", as the game marks them.
- A request's Info view (F in Quest, or at Elizabeth's counter) is read: "Treasure Hunting Milestone #4, ready to report, 4 of 50. Open a total of 200 treasure chests. Progress 200 of 200. Reward: Precious Egg x2. (Elizabeth's details). Difficulty 4 of 5". It said nothing before, and Up/Down there switched requests in silence. The request list also says each request's deadline ("Bring me oil., expired, deadline October 2nd") and "new" on one you haven't looked at, as the game's columns show.
- The town map says where your requests can be done. The game marks a destination with "!" when someone or something one of Elizabeth's requests needs is there, and "!!" for a Linked Episode; neither was said. Each destination now adds them before its Social Links: "Port Island Station, 5 of 5, Requests here: Shady-Looking Man, Weak Cat", "Student Dormitory, Linked Episode: Koromaru".
- Tartarus terminals say each floor's block ("Floor 5, Thebel, furthest floor reached"), the name the terminal shows in large letters for the floor you are on.
- Town info (F) reads the facilities under the headings the game draws ("Shops: Aohige Pharmacy, ... Food & Café: Chagall Café. Entertainment: ...") and ends with the destination's description ("A large mall located in the vast shopping area..."), which was not read.
- The save and load lists say what each slot's icons show: the moon on that day, the difficulty, and a holiday (the date drawn in red): "Slot 9: Makoto Yuki, Tuesday, April 21st, Evening, Waning crescent moon, level 3, Peaceful difficulty, Lounge, play time 5 hours 2 minutes".
- A missing person's profile, on the police station's bulletin board and in the camp's Missing Persons list, is read as separate sentences: "24 years old. Female. Part-time worker. Disappeared on 6/25 ...". The game writes each fact on its own line, and the lines ran together as "24 years old Female Part-time worker Disappeared".
- The part-time job card in the Calendar reads its lines as sentences too ("Time: Night. Pay: ¥2,500+ daily. Location: Paulownia Mall"), and a description broken across lines after a hyphen or slash is read as one word ("old-school", "Confuse/Charm", not "old- school").
- A mail arriving is announced: "New mail", once you are back exploring, while it is still unopened. The game only lights its mail icon, with no sound. The Slash key (Where am I) adds how many mails are unopened ("2 unread mails").
- The Velvet Room says what its fusion and compendium icons show. A fusion result the compendium doesn't hold yet (the game's "!" and "Unreg." mark) adds "not in the compendium", in Dyad, Special and Search Fusion; your equipped Persona says "equipped" in the base list and the registration list; a Special Fusion you can't make yet names the materials it's missing ("you have 2 of 3, missing King Frost"). Special Fusion also counted its materials backwards: a recipe whose materials you had none of said "ready to fuse", and one you could make said "you have 0 of 3". The compendium says how full it is as you open it ("19% complete"), "locked" on an entry locked against re-registration, and "locked" or "unlocked" as F changes it (F said nothing before).
- Shops say when a sale is on: on Mondays at the police station and Saturdays at Aohige Pharmacy your first visit of the day opens with "Shop, sale today", as the game's SALE badge shows (later visits that day just say "Shop") (the prices you hear are already the sale prices). The shopkeeper only mentions the sale on your second visit of the day. In the police station's buy lists, what the member wears now says "equipped" (the game's "E"), and the member list says what each one wears in that slot ("Yukari, Master's Garment"). Mayoido Antiques says "new" on the fusion results and trades it marks NEW. The compare view (F in a buy list or the antiques' fusion list) was silent; it now reads the item for the member shown, with each stat up or down against what they wear, then what they wear: "Junpei: Bullfighter's Cape, defense 185 up, effect +Magic evasion (low). Junpei equipped: Slugger's Jacket, defense 130, effect +40 HP". Up and Down change the item, Q and E the member, as before.
- Fuuka's support menu in Tartarus says the party's HP and SP and her own SP before her skills, as the panel beside the list shows them ("Makoto, level 40, HP 376 of 376, SP 228 of 228. ... Fuuka, navigator, SP 248 of 248. Jamming / 20 SP, 1 of 4"). Before, you had to press Shift+Apostrophe to hear them.

### Battle
- Whose turn it is and the target now also say the marks the game's target panel shows beside the stat arrows: Charged, Concentrating, and the shields that reflect physical or magic attacks ("Makoto, HP 569, SP 419, Concentrating"). Before, only the details keys read them.
- Shuffle Time opens with the Arcana Burst gauge the game draws under the cards: how many of its slots are filled and with which Major Arcana, in the order you took them ("Shuffle Time. Arcana Burst 2 of 13: Justice, Hermit").
- The battle lists say what their badges and greyed rows show. A skill you can't pay for now adds "not enough" ("Agidyne, 12 SP, not enough"). A skill, attack item or Theurgy whose element hits a weakness you've found on an enemy still standing adds "hits a weakness", the game's WEAK badge; on the Shift list a member who has such a skill adds "can hit a weakness". Choosing a target, an enemy whose affinity to that element you haven't found yet adds it, as the game's question mark over it: "Fire: unknown".
- The Trigger delay setting is gone, and a single trigger reaches the game the moment you pull it: RT dashes, LT shifts the turn in battle, with no wait. The delay held one trigger back in case the other followed for the mod's controller layer, which made every trigger press feel late. The layer still opens whenever both triggers are held; if one trigger lands well ahead of the other, the game gets that first press too (in battle, RT a moment early can open the Theurgy menu).
- A skill or attack that hits the same one several times reads every hit's damage again, as each hit lands, and the last hit adds what they came to: "38 damage", "57 damage", "97 damage, 192 total". Players asked to hear each number back; since the last release these hits were added up into one line per unit at the last hit ("192 damage in all"). With the game's damage numbers switched off, it is still one line at the end.
- Quick party checks in battle. The number keys 1 to 4 (outside battle they pick a kind of point of interest) are now your party's four slots: the first press says that member's name and HP, and each press of the same key after it the next part: SP, ailments, buffs and debuffs, the Theurgy gauge, then HP again. The name is only said when you switch to another slot. Shift with the key goes back a part. 5 says the navigator's SP on its own (Shift+Apostrophe still reads the whole party with her). On a controller, hold both triggers: the D-pad's up, right, down and left are the four slots, and A is the navigator.

### Audio description
- The narrator now dips the game's sound in 3D story scenes, battle scenes and Theurgies, as it already did in the animated movies. The narrator was always as loud there as in the movies, but the scene's music and sounds played on at full volume underneath. Now they drop to the same level a movie's sound drops to while a description speaks, and come back up when it ends or pauses for a character's line. Your game volume settings aren't touched.

## 0.7.0

### Menus
- Items and skills for the whole party (Bead Chain, Media and the like) can be used from the camp's Item and Skill menus. After choosing one, the mod read the member list ("Colton") as if you picked one member, and Enter did nothing. It now says "all allies" with each member's HP and SP, Enter uses it, and the new HP is read once it lands.
- The party key on the Stats list (F, the controller's X / Square) now says what it did: "Junpei joins the party", "Junpei leaves the party", "Colton can't leave the party", or "The party can't be changed here" where the game doesn't allow it (Tartarus's floors, for one). It was silent before, and the list kept calling the member "reserve" until you left Stats, so a change that had worked sounded like it hadn't. The list's "in party" and "reserve" now follow each press, and F1 leaves the party key out where it can't be used.
- Menu animation speed now works in battle too, only while a battle menu opens and before it takes your keys. The command wheel at the start of each turn takes your keys after about 20 ms instead of a third of a second, and the Theurgy list is read after about 60 ms instead of almost a second (at 16 times). Attacks, skills, Theurgy cut-ins and the enemies' turns keep their normal speed, and so do the characters on screen. The wait at the end of an action, before the next member's turn, is the action's own and is unchanged.
- A fusion's animation can be skipped, and the mod now says how: the game's skip takes two presses. Tab (the Menu button) pauses the animation and shows a skip prompt, now read as "Paused. Tab skips, Escape resumes."; Tab again skips to the new Persona, Escape goes on ("Resumed."). The first press was silent before, so the skip seemed not to work. With scene descriptions set to wait, skipping while a description held the scene left it standing still until Enter: the description now closes with the skip.
- Restaurants and other order lists (Hagakure, Wilduck and the like) say each dish's price and, with the list's heading, how much money you have ("Hagakure Ramen. What should I order...? You have 360 yen.", "Pork ramen, 900 yen, 1 of 1"). The screen showed both; neither was said.
- Spending all your money is said too ("Spent 110 yen" with 110 yen in your wallet): a purchase that left 0 yen was silent.
- Be Blue V's treatment (a teammate relearns a forgotten skill) works: the list of forgotten skills was silent and took no keys, so the 3000 yen paid left you stuck. Each skill is read with its cost and what it does, then the slots to choose the skill it replaces, and the swap is said ("Learned Garu, in place of Pulinpa").
- A member's Stats page: RT and LT now jump between its sections, as on every Persona page. They opened the game's Persona status (silently: the page already reads it) and Theurgy list (only once someone knew one). The page gains a Theurgy section with each Theurgy the member knows, its effect, and what fills their gauge. The keyboard's X (Persona status) now says "Persona status" as it opens and "Stats" as it closes.
- "What other players did today" (N / View in town) closes with Escape, C and B (Circle) as well as N / View: the cancel often did nothing before.
- Its activities are grouped under their kind: "Daily life, 74 percent" is said as you enter the group, and each activity under it is counted within it ("2 of 5"), as the Shadow analysis page is.
- At a low frame rate (a slow computer, or a busy one) the camp menu could ignore the arrow keys, and other menus could step their cursor twice: the mod ran several times in one of the game's frames and miscounted them. It now runs once a frame.
- Selling (and buying in the shops that ask how many outside Aohige Pharmacy): "How many?" now says the total as you change the count ("2, 360 yen"), as the screen shows it. Only the pharmacy's purchases said it before.
- The bulletin board in Fountain Square (Paulownia Mall) opens the Missing Persons list: it is now read as the camp's is (each case with its number, name, status and profile; F1 for the keys). It was silent, and until you found C to close it nothing else in the field answered.
- The police station's Sell Item: Q and E now say which category is up ("Sell Item, Armor, No items"), in the game's words; two empty categories in a row were silent before. A purchase or a sale no longer says "Shop" again before the next prompt.
- After a fusion accident (the Velvet Room's fusion goes wrong and makes another Persona), the new Persona's page is read ("Chi You, Tower, level 86", then its stats, skills and affinities, Space to go on): it was silent. When its Social Link then levels it up, "Level up!" and the new level are said from the top of the page, with no stat line cut off before them.
- The calendar in your dorm room (check it on the wall) is read as the camp's Calendar is: each day with its weekday, plans, holidays and moon, moving by day, week and month, and the part-time jobs. It was silent before.
- A request's details (the review key on the Request list) no longer add the task as the message file has it, with a hole where the item's name goes ("Show Elizabeth an."): the task the screen shows, with its item, is already read.

### Field
- Where am I no longer says a Tartarus objective ("Find a valuable treasure chest") after you've left Tartarus. Objectives were kept until the objective panel showed empty, so a place where it never came up kept the last floor's. They now belong to the place they were shown in and are forgotten when you go somewhere else.
- New: Always advantage (F2, Exploring, off by default), to make battles a little easier. Every battle you start by touching a Shadow begins with your advantage, as if you had struck it from behind: also when you strike it face to face and when it reaches you first. Boss and story battles stay as the game has them.
- Distance is heard the way Dark Vision plays it. A Shadow's snarl, the sonar and the route ping are half as loud at 3 meters as beside you and a quarter at 9, and a sound still playing follows you as you move. Before, a Shadow's snarl grew evenly over its whole 30 meters, so a few steps toward it or away changed almost nothing and you could not tell how near it was; the sonar was full inside 1.5 meters and faded evenly to its range's edge.
- Left and right follow Dark Vision's own width: within 3 meters a sound moves across by how far to the side the thing is, beyond that by its direction. It was 1 meter.
- The Placement setting (Sound) is gone: Dark Vision's stereo placement is the only one. Steam Audio's 3D and the plain pan are no longer offered.
- Top-down exploration is always on while you walk freely; its setting (Exploring) is gone.
- Stairs between the floors of one place are points of interest: "Stairs to floor 2" under Exits in the Iwatodai Strip Mall (all three floors), Paulownia Mall (up to Mandragora) and Club Escapade. You walk to them like any other point. They have a sonar sound of their own: four wooden knocks climbing like rungs (the Kingdom Hearts mod's ladder sound), heard from where you step onto the stairs so you can walk straight at it, faster and louder as you near it like every other sonar sound; once you are on the stairs it stays a couple of metres ahead of you along them, round their turns. (It first came from a marker at the stairway's far end, metres overhead and round a turn: walking to the stairs, the sound drifted to one side, then behind you.) The list's distance and direction to a stairway are to the same spot. It is under the sonar's Exits switch, plays when you select a stairway, and is in the sound test.
- Standing inside a wide exit or another thing's area, its sonar sound is heard in the middle, from no side. It came from the thing's marker, which can be off to one side of the area: stepping into Port Island Station's way to the outskirts flipped its sound from the right to the left.
- Every exit and door is heard from where it starts: the part of its doorway nearest you. The widest ones were still heard from their marker, which can be metres along the doorway from where you walk in: the school's front doors, the line across its Entranceway (18 m) and Port Island Station's street side (21 m).
- The points of interest list and the right stick give a thing's distance and direction to that same nearest part, as its sonar sound does, not to its marker: a wide exit you are about to walk into reads "1 meter" where it read 3, and a thing whose area you stand in reads as less than a meter.
- Walking onto another floor says just the floor ("Floor 2"). It said the whole place again ("Fountain Square, Paulownia Mall, floor 2"), and coming back down to a ground floor said only the place's name.
- New option, Same floor only (Exploring, off by default): the points of interest list and the sonar leave out everything on the other floors of the place; the stairs between floors stay.
- Area descriptions (the description key) are rewritten from screenshots of each place: what it is like to stand in and where things are from the entrance, at about the old length. The school's approach at dusk is described in the deep blue the game shows, not warm gold.
- A skill card is said as one when you get it ("Got Maragi skill card"), from a Tartarus chest, an item notice or a battle's results: it was said as its skill alone ("Got Maragi"), where the screen shows a card.
- The route sound when you select a point (straight, round, or unreachable) no longer calls Tartarus' stairs, teleporters and Gatekeepers unreachable from afar: their trigger floats above the floor, and the walk went there all along.
- A Tartarus floor lists its ways on (stairs, teleporter, doors) and its Gatekeeper wherever on the floor they are, past the points of interest range: after the 5F Gatekeeper the list said "No Exits" with the stairs 68 meters off.
- Inside a Monad room the list keeps to the room: it listed the floor's Head Up and Enter Door, which no path reaches from there (the walk said "Stuck, stopping").
- Walking to a breakable object in Tartarus stops as soon as your strike would break it, turned to face it: the strike-reach ring sounds, and Ctrl breaks it. The walk used to head for its middle, and where they stand in a ring the others blocked you and it said "Stuck, stopping".
- Strike assist also aims at breakable objects: with no Shadow in reach, a swing turns you to the nearest breakable object your strike would reach on any side, and the ring sounds for it from any side, as for a Shadow. Its help line in the mod settings says so.
- Where am I (Slash) no longer says an objective the game has stopped showing: "Return to the dorm" from your first school day was still said days later.
- After a late-story scene, its event no longer stays in the list: the spot left there only turns you back ("There's no time to look back."). Only the spot that starts a story scene is listed as its event.
- The desk in your room is listed as "Desk, Computer": the online game (Innocent Sin Online) is played at it, and only checking it told you so.
- Walk and use (Shift+Period) turns you to the thing once you stand still, then presses: arriving on someone's prompt while still sliding (Elizabeth in the back alley), you could end up facing away, the prompt gone and the press lost.
- In the dorm (and wherever floors are stacked) a floor no longer lists the stairs from the floor below that arrive on it: on 3F the exits are "Hallway 2F" and "Hallway 4F", not also "Hallway 3F". During the Dark Hour outside Tartarus (the 4/9 dorm escape, the full-moon operations' buildings) the list keeps to your floor too: the dorm's lounge listed every floor's rooms ("Your Room, 5 meters").
- 4/9, the dorm escape: the 2F hallway no longer lists "Head Upstairs", a spot at the stairs down that does nothing when checked (the way up is "Hallway 3F"). The same goes for a monorail "Vending Machine" that does nothing.
- 5/9: the way from the overhead bridge onto the monorail is listed under Exits as "Into the monorail", at any distance (it is 200 meters up the bridge). The bridge's other spots, which only turn the party back, were listed instead as plain "Event".
- A reward of yen (one of Elizabeth's requests) is said once: "Got 30000 yen" came twice, from the notice and again as the money arrived.
- The July hotel's third floor: each room's mirror says whether it shows your reflection ("Large Mirror, shows no reflection"), as a sighted player sees on walking in; the defective mirror is the one with none. Before, the only way to find it was to break each one in turn.
- A missing person in Tartarus is listed under People wherever they are on the floor ("Missing Person, Ayako Yoshimoto, 120 meters, south-east"), as the floor's objective asks you to find them. Past the list's range they were not listed at all.
- In Tartarus the "close" line names a Shadow that is not an ordinary one, as the list does: "The Reaper close, facing you", "Rare Shadow close, back turned". The Reaper was "Shadow close", so the line that came right before it caught you did not say what it was.
- A Rare Shadow's chase is told: "Rare Shadow fleeing" as it notices you and runs, and "Rare Shadow got away" when it vanishes (after about 15 seconds, or sooner once it loses you). Both were silent, and its growl rose as if it were hunting you while it ran away.
- Where am I (Slash) after loading another save no longer says the last game's objective: it says the new one's once it shows (or that none is shown yet).
- Where am I (Slash) says the moon as the date in the corner shows it: "full moon" on a full moon night, else the days to the next one ("full moon in 29 days", the game's LIMIT countdown), with the quarters and the new moon as the calendar marks them.
- The August full moon's underground base: below about 25 meters the mod lost track of you (no points of interest, no auto-walk, no sonar) on the way down to the Shadow. It took you for one of the game's spare field characters, which it parks under the map; it now tells them apart by where they are parked, not by depth.
- In that base the number on the place banner is a depth, and is said as one: "Underground, 33 meters" (it was "floor 33"; the game shows 33M, and its exits are named "17m Underground").
- A full moon's boss can be found: the spot that starts the fight (Fuuka's "Are you ready?") is listed under Events as "Large Shadow". On 11/3 the Moonlight Bridge's was 13 meters up the bridge with nothing listed but the party; the same goes for the monorail, Fuuka's rescue in Tartarus, the July hotel and the August base. Where the way to the boss is a named door or exit (9/5's Club Escapade, 10/4's Iwatodai Station), it says "Large Shadow" after its name and is listed under Events as well.
- Walking to a point and using it (Shift+Period) presses Space once the prompt has finished appearing and you have stopped: at a low frame rate the press came too early and the game ignored it (the July hotel's mirror).
- Where the game marks the objective on the minimap with a "!" (the faculty office on your first school day), that place is said with "objective" after its name ("Faculty Office, objective, 28 meters, 9 o'clock") and is listed under Events too (key 6), so it can be found without stepping through every door.
- The July full moon's hotel: its staircases are listed under Exits by the floor they lead to ("Stairs to floor 3"), and the auto-walk takes them. Before, they were left out, so the way up to the Shadow on the third floor could not be found. The floor you are on is said with the place ("Hotel Hallway, floor 2"), as the game's banner shows it. Only the stairs on your floor are listed, and the things you check on its ground floor (the information panel, the waiting booths, the reception desk, the entrance) are Objects, not Exits.
- On a Sunday or a holiday the time of day is "Daytime", as the game's date shows it (Slash, the day and time changes): it was called "Afternoon".

### Battle
- An All-Out Attack that ends the battle says who it defeated as its finishing cut plays ("2 Sky Balance defeated"), a few seconds before Shuffle Time or the results. In a battle with no Shuffle Time the line waited for the results and came together with "Victory", after the whole attack in silence; with Shuffle Time it came as the cards were dealt.
- Game over is quicker and quieter. One press of Enter, Space or A during the poem ends it and goes straight to the choices, even while the poem is still fading in (a press then did nothing, and after that each press only finished one line). The room's description no longer holds the scene before the poem, and "Paused" and "Resumed" are no longer said over it (the mod took the game over scene for a paused one with nothing pressed). Tab (the Menu button) still pauses the poem, as the game does, and that pause is now said.
- Every Persona and Shadow look (the description key on a battle target, a fusion or the compendium) is rewritten from the game's models: pose, shape and what the design means come first, nudity and allure are said as plainly as the screen shows them, and the full moon bosses now match their battle entrances. Every full moon boss's mask now names its arcana's numeral, and several bosses' looks were corrected where the old description misread the model.
- An enemy's second action in a turn is named as theirs: a boss's physical attack after its spell was said as "Makoto: Slash Attack", taken for a counter of the one it hit. Only a passive skill (a Counter) is now said under the name of the one it belongs to.
- The monorail battle's countdown says "Time's up" when it runs out. After "10 seconds left" nothing more was said until the game over.
- After escaping (Tactics, Escape) the results page is headed "Escaped", and "The enemies fled" when they ran; both were called "Victory".
- Analyze in battle: F1 (both triggers + Menu) also names Full Analysis (N, the pad's View) once the page shows it.
- Full Analysis in battle says what it found when it ends ("Weak to Ice. Nulls Strike. Drains Light. The rest normal"): the icons lit up in silence.
- "1 More!" is said when a weakness hit defeats its target too (the game shows its 1 MORE and you act again); it was only said after a Down.
- "Shift available" is said after a 1 More once the wheel shows Shift: the first 1 More of a battle used to say only "1 More!", as the Shift button was still sliding in.
- The party key (Shift+Apostrophe) ends with the navigator outside the party and her SP ("Fuuka, navigator, SP 248 of 299"), which pays for her support in Tartarus (Jamming, Sylphid Aura); the game shows it beside her menu.
- Giving a new skill up when all eight slots are full ("Forget Repel Wind?", yes) no longer says "Learned Repel Wind".
- Learning a skill after a battle with all eight slots full: F1 now says how to give the new skill up (up from the top row to the new skill, then Space or A, which asks "Forget ...?"). It said Escape goes back, and Escape does nothing there.
- A skill or attack that hits the same unit several times no longer reads every hit: at its last hit, each unit it hit gets one line with what it came to ("Makoto 147 damage in all"; a single hit, "Makoto 26 damage"). One boss's attack, six hits on each of four members, was 24 lines in a row; it is now four. Damage is said as the hit lands: it waited for the next turn, a second or two after the blow you heard.

### Achievements
- New: an achievement is said as it unlocks, with its name and description ("Achievement unlocked: SEES the Day. Joined the Specialized Extracurricular Execution Squad."). Steam shows unlocks only in its overlay, which a screen reader does not read. One you had unlocked before is not said again.

### Dialogue
- The descriptions of the person talking (the description key during a conversation) are rewritten from the game's portraits: their expression and bearing, then how they wear their outfit, and each pose says what it adds (a gesture, a look) instead of only the head's angle.
- A choice whose first answer is only "......" (one late in the story) is said as "ellipsis, 1 of 2" as it opens, as moving to it already said: it opened as "...... 1 of 2", which a screen reader reads as nothing or as dots.
- Confirming a line before its voice or reading has ended no longer says "Next" (or plays the end sound) as the window closes: the cue is for a line that waits for you, and you have already gone on.

### Audio description
- Theurgies are described as they play, like a movie: short descriptions timed between the members' shouts, read by the narrator or your screen reader as the Movies setting says. Every Theurgy of the main game is covered: yours, every party member's (Fuuka's Oracle is voiced from start to end and gets none) and the one an enemy uses late in the story. Episode Aigis's Theurgies are described too. A member's Persona is not named, as it changes during the story.
- A boss's entrance is described in full and waits for Enter, so you hear what you are up against: every full moon boss, and the other bosses of the story, Tartarus and its optional fights. So do the big reveals in battle and each member's first summon. The descriptions are new, written from the scenes and the bosses' models. With Auto on they go on by themselves once said; Tab and the pad's Menu button no longer open the battle menu behind them. A battle's quick moments (a boss falling, the monorail speeding up) are described as they play, as the animated movies are, with descriptions short enough to end inside their scene, so they no longer run on into the fight. The narrator pauses while a character speaks and goes on after the line. A battle line shown beside a battle scene (a boss's defeat with its fall) no longer holds its description back until the scene has ended.
- Descriptions in the story scenes played in the game's 3D engine always wait for Enter now, like a message window: the "Descriptions wait for Enter" setting is gone.
- Battle scenes are described too: a boss's entrance and fall, and the turns of its fight the camera stops for (the monorail's Shadow speeding the train up, Fuuka finding her power in her first battle), with the same settings as story scenes (the narrator or your screen reader), played over the scene as it moves (see above). Every story boss battle that has scenes of its own is covered, from the first night on the dorm roof (4/9) to the end of the game, along with the optional boss fights in Tartarus and each member's first summon in battle.
- A 3D scene's first description now waits for the scene to open: its music starts and its fade in from black ends before the description is said (and before its box pauses the scene). Before, most first descriptions came on the scene's first frame, so you heard them over the last scene's music, and the scene's own music only began once you pressed Enter.

### Social stats
- A stat that rises says by how much ("Academics up, 2 points"), and the Stats up screen says how far each stat is from its next rank ("Charm 1 Plain, 1 point to the next rank"), as its gauges show. A single point is no longer "1 points" (here and in "Bond deepened").

### Social Links
- A Social Link's picture (the description key in the camp menu) is rewritten from the art: pose and expression first, then the look.
- The "Personality" card a dorm hangout ends on (cooking, reading, a film with a member) is read: the member, what fills their Theurgy gauge, and the characteristic they gained with its effect ("Characteristic: Buff Boost. Increases the effects of buffs on self."). It was silent and waited for Space.
- The shrine's fortune ("Who should I think of...?") names each link as the game labels it, then the person, the arcana and the rank, and whether the link is reversed (the fortune can mend it) or ready to rank up: "Track Team, Kazushi Miyamoto, Chariot, rank 5, ready to rank up". Before, only the label was said ("Track Team"), where the game shows the person's portrait.
- A Social Link reaching its maximum is announced as such: "Social Link at max rank, Justice Social Link, Chihiro Fushimi, rank MAX". The card was read before it turned to MAX, so it said "Social Link rank up ... rank 9".
- The people list (the scanner) says "ready to rank up" after a Social Link partner whose next hangout will rank the link up, and so does the prompt as you walk up to them (with "reversed" for a reversed link). In the game this shows only on the town map's cards.
- "Ready to rank up" now follows the game's own rule everywhere it is said (the town map, the Social Link menu and Shift+backslash): a romance uses its own point table, and a link the game holds back (a social stat or the story gating its next hangout) is not called ready.

## 0.6.0

### Languages
- New: the mod speaks the game's 13 languages: English, Japanese, French, Italian, German, Spanish, Brazilian Portuguese, Polish, Turkish, Russian, Korean, Simplified and Traditional Chinese. By default it follows the language Steam runs the game in; Language of the mod (F2, Language) picks another. Menus, hints, places, portraits, the looks of Personas and Shadows and the audio descriptions are all translated, with the game's own names for its people, places and terms. In any language but English the audio descriptions are read by your screen reader: the narrator's recorded voice speaks English only.
- With the game in another language than English: shops, doors and exits in town are told apart by the game's own rows (they were listed as things, and every exit was "Go to"), Tartarus's and the Abyss's blocks get their descriptions, yes-or-no questions in Japanese and Chinese get their keys, Japanese and Chinese text is not broken by spaces at its line breaks, and dates, positions ("2 of 5") and counts are said in each language's own order and plural forms.

### Menus
- New: the contract can be filled in on a controller. A on a name opens an on-screen keyboard of the mod's: the D-pad walks a QWERTY grid read key by key with its place, A types, B erases the last letter (and, with nothing typed, closes the keyboard), Y toggles capitals, X reads the name, and Start saves it. Opening it says the field, what is in it and the key under the cursor; its buttons are read by the hints key (both triggers + Menu), whose layer works on the keyboard too. First letters are capitals by themselves. It plays the game's own menu sounds: the cursor as you move (at an edge the key is said again, with no sound, as in any menu), the confirm sound as a key is typed, the cancel sound on an erase and the page-turn sound on capitals. With capitals on, keys are read as "capital Q", and a capital letter typed into a name (on the keyboard too) is read as "capital M"; a typed space is read as "space". In Big Picture mode and on a Steam Deck, the game would open Steam's controller keyboard instead, which a screen reader does not read: the mod turns that down, so its own keyboard is used everywhere. On the keyboard, the contract is as before.
- Coming back to a menu from something the game handles itself (a shop's quantity, a page, a prompt) on the same row now reads that row again. Going back from a shop's "Is this what you want?" to the quantity and confirming again brought the prompt back in silence; going back from a quantity to the list was silent too.

### Dialogue
- In story scenes, a speaker who goes on is no longer named again when the scene closes and reopens the message window between their lines (Junpei's ghost story named him on each window). A scene's description read between two of their lines does not name them again either (the Mysterious Boy was named again after the lobby's description).
- The log (B) holds the navigator's and the party's remarks while exploring again, such as Mitsuru's warning about a locked treasure chest in Tartarus, and the audio descriptions of scenes. The game's own log leaves them out, and since the log was read from it they were missing (in Tartarus it was empty). They are listed in the order they were said, between the game's lines. An empty log says "None".

### Online features
- The game's online statistics are read, as menus (they need the game's Network Functions on, and a press of N, or View on a controller, as in the game). In town, N opens what other players did today, with the date: each kind of activity (daily life, Social Links, Tartarus) with its share, then the activities the game notes for it; up and down read them, and Tab (RT) jumps to the next kind. On a class question's answers, N opens how other players answered: a row per answer with its percentage, opening on the answer you are on. The title is said as it opens and the first row once the figures arrive. N, C or Escape (View or B) closes either, and closing other players' answers reads the answer you are on again. F1 names the keys.
- A choice list (a class question's answers, any question in a scene) reads the focused answer again when you come back to it from a screen opened over it, such as the log (B).

### Field
- New: walking on the keyboard. The game's movement keys always run (only a controller's stick could walk). Hold Alt to walk, as you hold Shift to dash; Shift still dashes while you hold Alt. Alt never opens the window's hidden system menu, and the mod's keys work while you hold it. The mod's walk to a point of interest keeps its running pace.
- New: Always dash (F2, Exploring, on by default). Outside Tartarus you dash whenever you move, as if Shift (RT) were held; holding Shift (RT) then runs, and Alt still walks. The mod's walk to a point of interest dashes too. In Tartarus and Episode Aigis' dungeons it does nothing, since a dash there widens what the Shadows notice. The game's own rule against dashing in some places still holds.
- The walk to a point of interest got a stress test over the dorm, school, stations, malls, shrine and club, and these fixes:
  - It no longer says "Stuck" from a spot pressed up against furniture. Beside Naganaki Shrine's see-saw, every walk from there failed: the path started on a scrap of walkable ground on the see-saw itself and led back into it. Paths now start from the floor under your feet, also for the door check, the sonar and the points of interest list; standing in the gap round a piece of furniture, the walk first steps out on the open side, and wedged in a corner it can back out the way you came.
  - The Net Cafe at the Iwatodai Strip Mall is reached again: its stairs run over the diner's closed door, which was taken for a door on the way, so the walk said there was no path.
  - Room doors set into a wall are in the points of interest list again, and the walk takes you to them: on the school's ground floor the Printing Room, Science Room, Home Ec Prep Room and the Event Bulletin Board, upstairs the PA Room, Computer Room, Student Council Room and Classroom 2-E (seen from downstairs), and the Storage Room on the school rooftop. The walking path to each ended on the far side of the wall, through a closed classroom door, so they were taken for being behind it. A thing in a wall is now reached from whichever side has no closed door on the way.
  - A shop vendor behind a counter (the School Store) is arrived at as soon as their prompt is up, instead of pushing into the counter and then circling the store.
  - Officer Kurosawa is no longer in the points of interest list or the sonar in Paulownia Mall. He stands inside the police station, behind its wall, and you cannot talk to him there: his shop opens at the Police Station's door, which stays in the list. The walk to him used to circle the plaza for about fifteen seconds and could end up through the back alley's exit. The list now leaves out anyone the game gives no way to talk to. Two more walk fixes came with this. A walk round something it cannot reach only heads for sides it can get to, and says "Stuck" within a few seconds. A walk to a person that passes through an exit stops there, and the place's name tells you where you are.
  - Planning a way between furniture (classroom 2-F's desks, the dorm's lounge) no longer makes the game hitch for up to a fiftieth of a second: the plan is spread over a few frames while you stand.
- The map in Tartarus (M) is read. It is the game's shortcut list, "Where should I go?", and each shortcut appears once you find what it leads to: Go to the Next Floor (the stairs) takes you up from anywhere on the floor, Use the Teleporter opens the terminal's floor list, and Return to Entrance and Enter Monad use the return device and the Monad door. Before you have found any of them, the map says "No shortcuts found yet" with the floor you are on. The mod said nothing on it before.
- New: Relaxed Reaper rate (F2, Exploring, off by default). In Tartarus, you can stay on a floor twice as long before the Reaper comes: about six minutes on a normal floor instead of three, and its quicker returns take twice as long too. Fuuka still warns you shortly before it arrives. Turned on while you are on a floor, the time left there doubles; turned off, it halves back.
- The mod's field sounds (sonar, wall tones, Shadow cues and sight zones) now go quiet whenever the game takes the hero from you: opening a door, checking or picking something up, a camera the game moves by itself. They come back the moment you can move again, so silence means wait.
- The people list now says when the game shows a speech bubble over someone: "something to say" (the students the guides tell you to talk to, in an investigation as on any day), and "overhear" for the ear the game puts over people chatting, whom you listen in on. Once heard they read "already spoken to" and "already heard" (before: "talked to" and "heard", which a screen reader made hard to tell apart from "talk"). A name with nothing after it used to stand for the speech bubble, and the ear was not told apart from it. The game's handwritten word icons are read too: "overhear, a buzz of chatter" over a crowd and "overhear, whispering" over people gossiping.

### Social Links
- Mutatsu's order quiz at Club Escapade (Tower): the bartender asks what a customer ordered by where they stand ("that girl by the entrance"), while the field names the customers by their looks. Each question is now followed by who it means ("That's the Unemotional Woman."), and the people list says where each customer stands, in the bartender's words ("Unemotional Woman (by the entrance)").

### Stability
- Fixed a crash ("Illegal call to StaticFindObject() while collecting garbage!") that could happen while a 3D scene's description held the scene (Description wait), most likely around a scene's end or with Auto on. The game frees its unused memory about every two seconds and lets other work run in the middle of it, and the mod's own work ran there too. The mod now waits until that cleanup is done.

## 0.5.0

### Audio description
- New setting, Faster narrator in 3D scenes (F2, Audio description; off by default): the narrator reads the descriptions of 3D story scenes 25, 50 or 75 percent faster, at the same pitch. The animated movies keep the normal speed, since their descriptions are timed between the lines.
- The descriptions' settings have a category of their own in the mod settings, Audio description, after Dialogue: Movies, 3D scenes, 3D scenes read by, Faster narrator in 3D scenes and Descriptions wait for Enter. The rest of Dialogue and movies is now Dialogue: Voiced dialogue, When a line ends, Read subtitles. The narrator's volume stays under Volume. Saved settings are kept.
- Every 3D story scene's description was rewritten, now that a description pauses the scene until you go on: the main story from start to finish, every Social Link and the team's Linked Episodes, the group outings and study nights, Elizabeth's requests and outings, Tartarus's one-time moments and the short field scenes. They speak to you in the second person ("You walk into the lounge"), say where a scene is when its lines don't, and are as full as the moment needs, with fewer, longer descriptions in place of many short ones. Scenes the dialogue already carries are left quiet. The animated movies are unchanged.
- Every 3D scene's description (the main story, Social Links, outings and part-time jobs, requests and Tartarus and field scenes) was checked against the scene itself and corrected where it was wrong: where it takes place (a booth sofa at the bar, not the counter; outside the arcade, not the fountain), who sits or stands where, who arrives and who leaves, what is handed over, and the body language the dialogue only hints at (folded arms, a hand pressed to the chest, looking away).
- "3D scenes" (F2, Audio description) is now on, suppress repeated descriptions, or off. Suppress repeated descriptions reads each description once: one you have heard (gone on from with Enter or Auto, or heard to its end) is not read again when its scene comes back. Who reads them, the narrator's voice or your screen reader, is its own row, "3D scenes read by"; a saved screen-reader choice carries over.
- The scenes that repeat are described again, for a first look: the job shifts at Chagall Café, Be Blue V and the cinema, coffee, meals, karaoke, the arcade and films on your own, studying, school mornings and lessons, the fusion animation, the Velvet Room door and Elizabeth's calls, the dorm's deliveries, and Tartarus's golden hand, chests, clocks, Monad doors and the Reaper. With suppress repeated descriptions on, each is read the first time only.
- A 3D scene's description read by your screen reader now ends with "Next" (or the sound chosen in "When a line ends") once it waits for you, as a message window does; only the narrator's voice gave one before. As with message windows, none is given under Auto, which goes on by itself, and fast-forward skips the descriptions it passes as it skips the dialogue.
- With the game's Auto on, a 3D scene's description no longer starts over someone talking: Auto lets the scene run on through its lines, and a description whose moment came during a line was read over the voice. It now waits until the line ends.
- A 3D scene's description no longer plays a sound as it appears, as a dialogue window doesn't; going on from it still makes the page-turn sound.
- About 30 Social Link scenes never played their descriptions, because the game names the scene after another one: the evening hangouts in the dorm with the team, the films at the cinema with Yukari, Akihiko, Mitsuru, Yuko, Chihiro and others, and two of Koromaru's scenes (the angry dog, and the collar at the shrine). Descriptions are now found by the scene the game plays, whatever it is called.

### Battle
- The box the game slides in during a turn is read: a boss's warnings before a big attack ("is charging up...", "has set its sights!", "is targeting Mitsuru!", "'s glare sharpens!", "is almost done charging up...!"), stat changes and their end ("Attack up!", "Defense reverted!"), what an enemy does instead of attacking ("Supreme Hand is waiting...", "ran away..."), and why a command did nothing ("Insufficient SP!", "No effect!"). Ailments are left to the line that names who took them.
- An enemy that runs away is no longer called defeated.
- A and D change target in Analyze again, as in the game, beside Q and E: since Analyze became a page, the mod had taken them.

### Field
- New: the number keys 1 to 7 each pick one category of points of interest: 1 exits, 2 doors, 3 people, 4 shops, 5 objects, 6 events, 7 Shadows. The first press selects that category's nearest, each press after it the next one out, wrapping round; Shift goes back (as the first press, the farthest). The thing is said straight away, without its category ("No Shadows" when there are none near).
- Comma no longer says a point's category before it ("Objects, Vending Machine, ..."): you hear the thing itself at once.
- With Strike assist on, the strike-reach ring now sounds for a Shadow in reach on any side, not only in front of you: the assist turns you to it as you swing, so a Shadow coming at your back could already be struck, but the ring stayed silent until a swing had turned you round.
- In top-down exploration the wall behind you keeps sounding while you walk: walking away from a wall cut its tone at once, so you lost where it was.
- New: Shadow sight (F2, Exploring, on by default). In Tartarus, each nearby Shadow's sight is a zone on the ground that sizzles from its edge nearest you, heard from where that edge is, for as long as the edge is within the Shadow sight range (10 meters by default, 2 to 16): louder and higher by an even step for every metre nearer, loudest at the edge, so you hear it close in or fall away as you walk. Step over it and the Shadow notices you. The three nearest zones sound at once. It is the game's own test, read from each Shadow: how far and how wide it sees for its mood (an angry Shadow sees farther and only to its front), the wider sight when you dash, which way it faces, and walls, which block its view and cut its zone. While a wall hides you from a Shadow that would otherwise see you, a muffled hum plays. Shadows chasing you, and every Shadow while Fuuka's Jamming hides you, are left out. The sounds are Grim Dark's harmful-ground sounds. Both are in the sound test.
- Characters the game lets you talk to but who have no model of their own in their spot are listed again: the Weak Cat at the Station Outskirts was left off the list and the radar.
- A few named characters the game places without a name of their own are called by their name instead of "Person": Officer Kurosawa outside the Paulownia Mall police station, and Mitsuru, Junpei, Akihiko, the bartender and others on certain days.
- A Social Link partner you have not begun a link with is no longer given away by their arcana: the field and the town map's list of who is where say "Unknown Arcana" until the link is formed (the game's own prompt shows the arcana only then too).

### Menus
- The camp's member lists say who is in your active party: "Yukari, reserve, level 90, ...", "Akihiko, in party", "Fuuka, navigator". This covers Stats and its Tactics, Skill, Item and Equip, and a shop's "For whom?". A list that holds only your party, as early in the year, is read as before.
- New: the mod's keys can be changed. Mod keys, at the end of Controls in the mod settings (F2), now opens a list of every keyboard key the mod adds: Enter (A) on one, then press the key you want. Keys that go back with Shift move with their key and are not listed separately. A key another action already has swaps with it, the game's own keys (moving, Space, Enter, Escape, Backspace, Tab) are refused with the game's buzz, Delete (X) puts one back on its default and the last row resets them all. Your keys are saved in keys.ini beside settings.ini. Escape (B) goes back to the settings rather than closing them. The controller's keys stay as they are.
- The help that names the mod's keys (F1 in the field, the Shift+F1 and F2 reminder, the game's Config screens, the Sonar setting) says each key where you put it. Punctuation keys are named in words ("Period", "Apostrophe") in Shift+F1 and the Mod keys list, where they were the bare character, which screen readers can leave unsaid.
- The mod's settings (F2) now pause the game while you are exploring, as the camp menu does: Shadows, characters and the field's sounds stand still until you close them, so a Shadow in Tartarus can no longer reach you while you change a setting.
- A text in the mail list could be read with a line someone had said to you earlier in the place of its sender (and, opened, with another old line before its message): the game had loaded the text into the memory that conversation used. Only the text's own sender and message are read now.
- Escape now goes back on every step of a menu, including the ones where the game takes the keys itself: the calendar's part-time jobs, a shop's quantity, Theurgy's personality page, an open mail, the area map and others. C, the game's own key, works as before.
- F1 now also knows: the battle's Persona page (Space equips the one shown from a skill list; from Shift or Survey Q and E switch member), a member's Persona status opened from Stats, a level up's skill learning (no Persona switching), the Overstock's stats page, Rush running (Tab or C stops it), an open text (Space replies), a request's info (up and down switch request), the shop's second views and the antique shop's Fuse Equipment, a music row in Config (Space opens the playlist), the title menu (Z plays the credits), the boot notices (any key), the location list (Tab zooms the map), the town map's entrance list (Escape back to the map), a list you cannot cancel, and the fusion animation's controller button. Movies: Tab skips only while paused, so Tab twice from a playing movie. After a fusion's animation, F1 no longer offers its skip.
- A request's info (F on a request) keeps the requests screen up, so its keys are its own rather than the field's.
- F1 gives the right keys on more screens. Analyze names the arrows and Tab's sections besides its target keys. Fixed or completed: the camp menu, the Persona page (F reads a line again), Tactics (F joins or leaves the party), a member's stats, the shop's quantity (left and right change it by ten) and its buy list (back, not leave, when the shop has a top menu), the town map, the Velvet Room's compendium (Space opens the page) and Persona pages (Q and E switch Persona), the Overstock's controller wording and the results' controller wording. A yes or no question in a system window gives its yes and no keys, a dictionary term says Space continues, the system notice that takes any key says so, and learning a skill and the Game Over poem keep their keys when you come back to them.
- Semicolon (triggers + B) on a Social Link in the camp menu, or on its page, describes the picture the menu draws beside it, written from the game's own artwork: each partner, both halves of the old couple, and the team's collage of faces, which grows as members join.

### Mod settings
- Every mod setting now runs from off, or its least, at the left to on, or its most, at the right, so Left turns a setting off or down and Right turns it on or up, as in most menus. On/off rows are Off, On; Wall tones Off, while moving, continuous; Plays the selected point, the category, everything; Voiced dialogue not read, name only, read aloud; When a line ends, Movies and 3D scenes start from Off; Menu animation speed, Trigger delay and the narrator's speed grow from Off. The volumes and ranges already grew to the right. Before, Off was at the right end, as the game's own Config draws its ON and OFF; the game's Config itself is unchanged. Saved settings are kept.

## 0.4.0

### Audio description
- Descriptions in 3D story scenes can wait for you like a message window (Descriptions wait for Enter, on by default): each one pauses the scene, plays the game's message-window sound, is read by the narrator or your screen reader, and waits for Enter, Space or A, which plays the sound a message window makes when you press past a page and goes on. Pressing while the narrator speaks cuts the description short. With Auto on, the box goes on by itself once the description has been said, as the game's own lines do; fast-forward skips descriptions as before. They are also in the log (B). Turn the option off to have them fitted between the lines while the scene plays, as before. The animated movies never wait: their descriptions stay timed between the lines.
- More 3D story scenes are described: April's main story (the hero's arrival, the dorm, meeting the chairman, the boy in striped pyjamas, the first days at school, the first Dark Hour and the awakening on the roof), studying at your desk or in the library, Elizabeth's requests (her calls, the outings around the city and the school, her challenge) and the teachers' requests, the Velvet Room's fusion animations, short field moments (the claw machine, the Velvet Room door, the club, the dorm lounge, Aigis running ahead on the island) and Tartarus's own moments (the golden hand Shadow that runs, chests, the Reaper's arrival, the great clock, the party's first steps inside). Social Links have begun with Yukari's, from the rooftop to the last ranks, and Junpei's (the arcade, the watermelon, the flowers, the shrine, the manga nights and the rooftop garden).
- About 140 descriptions in 3D scenes ran into a moment where the scene stops for a line, and the narrator paused mid-word until you moved on. Every scene's stops are now known exactly, and those descriptions were shortened or moved so each one ends before the scene stops.
- Fast-forwarding a 3D scene is followed as part of the scene instead of as its end: a description is never finished over fast-forward (one in its last second used to play on), the descriptions you speed past are left out, and the rest play as the scene goes on.

### Shops
- Opening a shop says only its name ("Shop"); your money is no longer read with it. The status key still reads it.
- Slash (Where am I) works in a shop: it said "Not in the field". It names the place you walked in from (the shop's own room has no name in the game).
- After choosing Buy Weapon and a member, the list starts at the first weapon instead of repeating "Buy Weapon, for Colton". Any list whose heading is only the choices you just made skips it the same way.

### Mail
- Opening a mail from the list reads its text: the sender and subject, which the list just said, are no longer read again first. The review key still reads it whole.
- Going back from a mail to the list says the mail you were on again.
- Turning down a hangout or an outing in a mail's reply takes you back to the inbox, on that mail, instead of leaving you on the mail you already answered.

### Messages, log and travel
- The log (B) reads each line from the game's own log, so the line you hear is the one whose voice plays when you confirm it. Before, every line could be read one older than the game's, after a voiced page or fast-forwarding.
- "Where should I go?" is said once per trip: pressing M says it, but the list of entrances after you pick a place on the town map (Paulownia Mall's, for one) and M's list again after you back out of the town map do not repeat it.
- A line the game marks as voiced but has no voice for is read at once. After Junpei's arcade hangout, "The Strength of Junpei's Persona, Hermes, was raised by 3." stayed silent until the review key.
- Saving says "Saved" with the slot, and the slot is no longer read again over it, which cut "Saved" off.
- Little pictures in a message are left out unless they sit between words, where they still read as "a key". The Game Parade Newsletter's subject was read "a keya keya key GAMES a keya key".

### Punctuation and unknown entries
- A line that is only punctuation is now said: a page where someone answers "......" reads "Junpei: ellipsis" instead of just the name (screen readers skip a bare ellipsis), and an answer of "..." in a choice list reads "ellipsis, 2 of 3" instead of only its position. Question marks, exclamation marks and dashes on their own are named the same way. A speaker the game hides as "???" is read as "Unknown".
- The compendium names a Persona you have not registered "Unknown" ("Unknown, Magician, level 50"), as the game shows question marks there. Before, the row began with the arcana and nothing where the name goes.

### Persona and Shadow descriptions
- Semicolon (triggers + B) on a Persona or a Shadow describes how it looks: every Persona, the DLC ones included, every Shadow and each of its recoloured siblings, the full-moon bosses and the people you fight, written from the game's own 3D models in the style of the portrait descriptions. In battle it describes the enemy under the cursor (a party member: their Persona); it also works on any Persona status page (a fusion's result, a level up, the camp's Persona list, Shuffle Time), the fusion and search lists, the compendium's registered entries and the registry list, the battle's skill list (the Persona heading it, the one Q and E switched to) and a Persona learning a skill, also while a message covers its page.

### Wall tones
- The wall tones keep playing while a point you chose with Comma, the points of interest list or the right stick is heard alone. They used to fall silent until it ended.
- The Wall tones setting has a third choice, Continuous: the tones play all the time, standing still too. Only while moving (as before, and the default) and Off are the others.
- New setting, Wall tone range (Exploring): how far away a wall starts to sound, 1 to 10 meters, 5 by default. It applies in both camera modes. In top-down exploration the tones used to reach only 3 meters; they now reach the same 5 meters as with the game's camera.
- Wall tones follow your walking more closely: a change in a tone's volume now settles in about 5 ms instead of 15, and the tones are worked out from where you will be a frame later rather than where you were a frame ago: roughly 25 to 45 ms sooner in all.

### Sound timing
- The sonar's beats, the focused thing's beat and the strike ring now keep an even rhythm. Each beat used to start on the game's next frame and the mixer's next 10 ms block, so beats one period apart could land up to a frame and a half apart. Now each one starts at the exact moment it is due.
- Sounds from places (the sonar, a Shadow's snarl, the focused thing) are heard from where you and the camera will be a frame later, as the wall tones are, so they keep their place as you run past or turn the camera.

### Title screen
- The credits that Z (L1) opens from the title menu are announced: "Credits", then "Credits paused" when you pause them, with what to press. Before, they rolled in silence and the title menu took no keys until they ended, so the game seemed to have stopped responding. Enter (A) pauses them; while they are paused, Tab (the Menu button) skips them and Enter resumes them. Backslash reads the names on screen.

### Mod settings
- The Sonar rows and the Sound test's sonar sounds are named by their kind alone ("Exits", "Door") instead of starting each with "Sonar:".
- Every setting's values run in the order of the game's own Config menu: On is to the left of Off, and Off is always at the right end (Audio description, Menu animation speed, Trigger delay and When a line ends included), so Left turns a setting on and Right turns it off, as in the game. Voiced dialogue runs from read aloud to not read. Numbers still grow to the right.
- The settings are regrouped. A new Volume category holds every volume: Master, Sonar, Wall tones, Shadow sounds and Audio description (the wall tone volume was under Exploring, the sonar's under Sonar, the narrator's under Dialogue and movies). Sound keeps Placement and Lower pitch behind you. Rows no longer repeat their category's name: under Sonar, "Plays" and "Range"; under Volume, "Master" and "Sonar". "Controller trigger delay" is now "Trigger delay" and "Read cutscene subtitles" is "Read subtitles". Exploring lists Top-down exploration and the points of interest range first, then the wall tones, then the Shadow options. Saved settings are kept.
- New defaults: the Sonar, Wall tones and Shadow sounds volumes start at 50 percent (they were 80, 100 and 60). Volumes you have already set are kept.
- The Descriptions in menus setting is removed: a skill's, item's, gear's or setting's description is always read after its row, and the details keys read it again.

### Menus
- A menu opened by confirming a row no longer starts by repeating that row's name: Item in the camp lands straight on the first member instead of "Item, Makoto...". A menu opened any other way still says its name, and a title that asks something keeps its question. Likewise, the list a confirm opens does not start with the name just chosen, at any depth: confirming a member in Equip says "Weapon: ..." rather than "Colton, Weapon: ...", and confirming Armor goes straight to the first piece of armor. Backing out into a list you were already in does not repeat its heading either: back from the armor list you hear "Armor: Bulletproof Shirt", not "Colton, Armor: ...".
- New setting, Menu animation speed (Controls and help; off by default): while a menu is up, the game runs 4, 8 or 16 times faster, so its opening slides and transitions finish sooner and the menu takes your keys sooner. At 16 times the camp menu opens in about a twentieth of a second instead of a third, and the Velvet Room's menu in under a fifth of a second instead of two. The game's menu sounds still play. The phone (Mail) slides in and out at the faster speed too (its opening was left at normal speed). The speed is on only while a menu is busy (opening, closing, changing lists, carrying out a choice): a menu waiting for your key runs at normal speed, so the idle lines the game times while you browse (Igor's "Take all the time you need", the shopkeepers') come at their normal pace instead of sixteen times as often. Characters on screen keep their normal speed, so their looping animations and the sounds in them (the hero's cards at the fusion table, which played many times a second) are as in the game. Battles, story scenes and conversations keep their normal speed.

### Battle
- Analyze is a page you move through, like a Persona's status page. It opens on the enemy's name and health. Down goes through its arcana, level, maximum HP and maximum SP, then each affinity on a line of its own ("Fire: weak", "Slash: normal", "Dark: unknown"), then the "Skill and attack type" panel (each skill's description is in the detail lines), then what it drops. Tab and Shift+Tab (the triggers) jump between Affinities, Skill and attack type, and Drops. Changing target (A and D, LB and RB) goes back to the new target's name. What the game still hides is said as unknown, as the screen shows it ("Level unknown", "Unknown" under Skill and attack type). Before, Analyze said only the name, health and level, and the rest waited in the detail lines.
- Analyze no longer gives away a Shadow's level before the game shows it (the screen draws "Lv ??" until then).
- A foe's Light and Dark affinities are named right. A Shadow weak to Light was said to be weak to Dark, and one weak to Dark left that weakness out.
- A physical skill's HP cost is no longer read as damage to the one using it: the skill list already says the price.

### Personas
- A Persona's status page (the camp, fusion results, the Compendium, level ups, in battle) reads all nine affinities, one line each, normal ones too: "Slash: normal", "Fire: weak", as the page's icon row shows them. Before, only weaknesses and resistances were read.
- Persona affinities (the Persona page, fusion and Compendium) are read from the Personas' own table. The mod could read the enemies' table instead, which uses the same numbers for different monsters: Omoikane was said to null Strike and Fire, drain Elec and repel Dark, when it resists Elec and is weak to Dark. Episode Aigis keeps its own copies of the game's tables (skill names and costs, fusion, Persona affinities, names, the minimap, system text); the mod now reads the copy for the story you are playing, the same one the game reads, instead of whichever was loaded last.

### Config
- The Dungeon BGM and Boss Battle BGM playlists move with the arrows again: the mod moved the other playlist's cursor, so the list jumped around and Space could set a track you had not heard.
- Space or Enter on a BGM row opens its playlist. It used to save and leave the page.
- The track a playlist has set is said as "current", and setting one says it again with "current".
- A BGM playlist is named after its row ("Change Battle BGM") and split in two sections, each with its own positions: Modes (Default, Random, Favorited, each said with what it does) and Tracks. Tab and Shift+Tab (RT and LT) jump between them.
- In a playlist, F (X) says "playing" or "stopped", and E (RB), the game's favorite key, says "favorite" or "not a favorite". The track playing and your favorites are part of each row, and Favorited says "no favorites yet" while it cannot be set. F1 lists these keys.
- Change Voice Language says the new language as you switch it. It always read English and stayed silent on a change.

### Field
- In top-down exploration, the back alley behind Fountain Square (the way to the Velvet Room) is turned to match the way you walk in. The game moves you there by a jump: you walk north up the passage and arrive facing along the alley, which runs east. Inside the alley, up now keeps going toward the Velvet Room's door and down takes you back out, so the way you walked in continues instead of turning a corner. Compass directions in the alley follow the turn. Back in the plaza, north is the map's north again. The school rooftop is turned the same way: its stairs turn back on themselves, so on the roof up leads away from the stairwell door. A new setting, Keep your heading through passages (Exploring, on by default), turns this off.
- Top-down exploration keeps the camera facing north everywhere you walk. Some places hand the view to a scene camera of their own where you stand: by the Velvet Room's door in Paulownia Mall it turned about a quarter turn away from north, the station and the strip mall have them too, and your room had a fixed camera. While the mode holds, those scene cameras are off and the north camera shows the whole field; the mod also no longer has to turn the camera back every frame there. Walking and sound already went by north and are unchanged. Story scenes, conversations, menus and battles keep the game's own cameras.
- Opening the travel list (LB / M) no longer says the area's name before "Where should I go?", and closing it no longer says the area again.
- Auto-walk to a staircase takes the landing's own way to it. On the dorm's 2F landing it cut across the stairs down, so on the night of April 9 every walk to the 3F stairs ended in "It's not safe down below...".
- When the walk reaches someone's side but the game shows no prompt there, it goes round to another side instead of saying "Stuck". It gave up one step from the Suspicious Man in Club Escapade.
- Yukari is listed by name during the dorm escape. She was listed as "Person".
- People who sell you something are listed under Shops, not People: Octopia's takoyaki stand (the New Year's one too), the Flower Shop Lady, the School Store Vendor, the 6HARA Clerk, the Luxury Shopkeeper, the Suspicious Man and the Fortune-Teller.

### Notices
- "Next" on the Stats up panel waits until Space closes it. It was said as the panel rose, while the game still ignored the key; a press then did nothing. The same false start could give "Next" early on the victory pages.

### Requests
- A request's reward is read when you report it to Elizabeth ("Got ..."). The request list hid the notice. The Stats up notice is read over any menu too.

### Camp menu
- An arrow pressed while the camp menu closes says nothing. It read the next entry, which the game had already stopped listening to.

## 0.3.0

### New name
- The mod is now called Arcana. It says "Arcana loaded" when the game starts.
- The mod's folder in `Win64` is now `Arcana`, holding `arcana.dll`. When updating, delete the old `Win64\P3RAccess` folder.
- Settings and logs are now in `%LOCALAPPDATA%\Arcana`, and the log is `arcana.log`. The old `%LOCALAPPDATA%\P3RAccess` folder, with your settings, is moved there the first time the game starts.
- The download is now `arcana-<version>.zip`, from https://github.com/ChipsAhoiMcCoy/arcana.

### Auto-walk
- It moves the hero straight along its way at any angle, as a stick held exactly that way would, instead of the nearest of the eight directions the movement keys give: it keeps to narrow ways between furniture, takes the shortest line, and no camera angle can turn it off course. If the game does not take this, the walk goes back to the movement keys by itself.
- Things set into the wall, whose spot the hero can only reach the edge of (the radiator and the mirror in your room), are arrived at: the walk said "Stuck" a step away from them.
- Prompts for things passed on the way are no longer read, so they are not taken for arriving. The prompt up when the walk ends is read as before.
- Comma selects the nearest point of interest, whatever its category, and says it as the bracket keys do; pressed again it moves to the next nearest, and Shift+Comma goes back. It does not walk: press Apostrophe or Period to go there. It has no controller button: the right stick already finds things.
- Period walks to the selected point, as Apostrophe does, so Comma and Period sit together.
- Walking to the selected point and using it is now Shift+Period instead of Shift+Enter.
- The category is said once, first, as you enter it (the bracket keys, the controller's layer, Comma landing in another category): "Objects, Vending Machine, 3 meters, north, 1 of 4". Moving through the category says each point without it: "Desk, 2 meters, east, 2 of 4".

### Shadows in Tartarus
- The nearest Shadow within 30 m snarls steadily from where it is, instead of a growl repeated faster as it nears. It is louder the closer it is and higher while it hunts you. Its facing changes the sound, not its pitch: bright when it faces you, duller as it turns away, and muffled with a wobble once you are behind it, where a strike brings the advantage. Follow the wobble to sneak up on it.
- The mod's own alarm when a Shadow notices you is gone: the game sounds one itself.
- "Behind" now uses the game's own rule, more than 90 degrees off the Shadow's front (it was 110): the wobble, the spoken "Shadow close, back turned" and the behind ring agree with the advantage the game gives.
- The strike ring starts the moment any of the Shadow's body is within your strike, the game's own test (it counted a little short, 40 cm off the game's reach). It keeps ringing through your swing; it used to stop as you swung.
- Strike assist (a new setting, on): when you attack with a Shadow close enough that your strike would reach it if you faced it, from any side, you turn to face it as the swing starts. Your reach stays the same.
- The sound test has "Shadow, facing you", "Shadow, hunting you" and "Shadow, back turned".
- The log records each Shadow coming into your strike's reach, you stepping into its attack zone, each swing, and how each battle began.

### Focus ping
- Whenever something is focused (the list's keys, Comma, Shift+Semicolon or the right stick), Grim Dark's route ping plays once from where it is, as it does when Grim Dark's review cursor lands on something: one sound for in sight with a straight walk, one for a walk round something, one for no way there. It plays with the sonar off too; with it on, the thing's own sound follows.

### Wall tones
- The wall tones play only while you move (the stick, the keys or the auto-walk, even pushing into a wall), in either camera mode, and are quiet while you stand still.

### Audio description in story scenes (new)
- Story scenes played in the game's 3D engine, not only the animated movies, can now be described, in the same narrator voice, between the lines and never over them. The descriptions follow the scene's own clock, wait while a line is on screen, and stay quiet while you fast-forward. Described so far: the main story from the May full moon's monorail operation (Yukari climbing the ladder at the stopped monorail) to the end of the game, and side events (school days, exams, the nurse's office, the night walks with Koromaru, the new gear and Theurgy in Tartarus, time alone at the arcade, the cinema and the restaurants, and part-time jobs).
- Two settings choose how descriptions are given, one for the animated movies (Audio description in movies) and one for the 3D scenes (Audio description in 3D scenes): by the narrator's voice, as text read by your screen reader, or off. Your earlier on or off for the movies is kept.

### Descriptions read again
- Skills, items, gear, the camp menu's entries and Config's settings read their description after their name and position again, in the camp menu, in battle, on a Persona's status page and in fusion inheritance: "Maeiga, 16 SP, 2 of 7, Deals medium Dark damage to all foes." They had moved to the details keys, where players did not find them.
- A new setting, Descriptions in menus (Controls and help, on), turns this off for those who prefer the names alone; the details keys still read every description either way.
- In battle, whoever is in focus and a party member's details (HP, SP, ailments, affinities, Persona) stay on the details keys.

### Fixes
- At the fortune-teller in Club Escapade, and the other scripts that show your wallet before naming a price, no longer reads "Price 100000000 yen" before the choices. That number is the game's own "no price yet"; the real price is read once the game names it.
- Things on another floor you can walk to by stairs are listed again: from Paulownia Mall's fountain, Mandragora upstairs (and from upstairs, the shops below) were left out, so the karaoke bar could not be found or walked to.
- Tutorials name the keys the game draws: battle tutorials read from the Tutorial list said the field's keys ("Pressing H during battle will let you Rush", Shift for Theurgy, U for Tactics; the game draws Tab, T and W), Assist said E for F, Auto-Recover said E for Y, and Full Analysis, Oracle, the network tips and the sword strike said only "a key" (N, N, N and Ctrl).
- F1 in Tartarus says what N does: it opens the navigator's support skills (Escape Route, Jamming, Tartarus Search). It said only "N Navi".
- Pressing any button on a controller stops what is being said, as a key does with a screen reader: confirming an item no longer leaves its description reading on (the Beef Bowl CD). With SAPI or OneCore instead of a screen reader, any key but Shift, Ctrl and Alt does the same.
- Party chatter in the field whose voice is only a short reaction (a grunt or a laugh, not the words) is read again. On the monorail's Overhead Bridge, Junpei's "Alright, bring on the big one!" and Yukari's "Hey, don't get too excited and do something stupid" were silent. Chatter the game voices in full is still left to its voice.
- In the top-down mode the auto-walk no longer runs into the walls where the game's camera does not face north (your room in the dorm): it steered by the camera while the hero walks by the compass, and said "Stopped" or "Stuck" short of the desk, bed and closet.
- A mail is no longer read again after you answer its reply choice (the part-time job's mail was read a second time as the loading began). An item notice or a "Stats up!" panel with a message window over it is not read again either when the window closes.
- Back on that mail after its reply choice, when the game leaves you on it (turning down a hangout), its sender and title are said: it was silent.
- "Next", or the sound chosen in the Voice end sound setting, is said once A or Cross continues, not as the screen opens while its animation still plays: on the "Stats up!" panel, an item or money notice, a Social Link's rank card, and each victory page (the summary, the level-ups, the hero's page, a Persona's status page). The mod knows it from the game itself asking for the button, or the victory screen's own OK prompt, never from a timer.
- Two "Stats up!" panels in a row (Charm, then Courage) each read their stats: the second was silent.
- Voiced lines in field events (Mitsuru on the radio as you arrive at the Overhead Bridge, Junpei inside the monorail) end with "Next" again. The mod read the line's voice number wrong whenever it was above 255, so it never noticed the voice begin.
- "Auto on" and "Auto off" are said only when you switch Auto yourself (Shift, or X / Square on a controller). The game turns Auto off by itself where a scene's dialogue ends, and saying so talked over the scene's first description.
- "Next" waits for the narrator to finish a description before it is said, instead of talking over it.
- The morning walk at the school gate no longer says Junpei is with you: the friend who greets you there changes from day to day.

## 0.2.0

### Top-down exploration (new; to be tried)
- While you walk freely, the camera stays facing north and cannot be turned: up always walks north. The game's own sounds and the mod's are heard from where you stand with north ahead, as if from above, so a Shadow's growl comes from the Shadow. Conversations, story scenes, menus and battles keep the game's camera and sound. The Top-down exploration setting (Exploring) switches it off.
- Up walks north everywhere. Where the game shows a place from a fixed scene camera of its own (Fountain Square, the station, many rooms), up walked toward that camera's view instead, so sounds slid past sideways while you walked straight.
- North is the corner map's up in every place: where the game draws a map turned (Port Island Station, your room, the Command Room and others), north turns with it.
- The right stick scans a direction: push it toward one to hear the nearest point of interest that way, its distance and how far the wall is, and to hear that point's sound from where it is.
- RT while the right stick is on a point walks there and uses it (checks, talks, opens) once its prompt comes up. That RT never dashes.
- Directions in the points of interest list are given by the compass ("north-east") in this mode.
- The wall tones in this mode play only while you move, reach 3 m and leave out the direction behind your walk: fixed to the compass, they had found a wall in three or four directions all the time.
- In this mode the wall tones went quiet when you walked straight into a wall, just as it was nearest, because the hero had stopped moving. They now play while you push a direction, whether or not the hero gets anywhere.
- New sound placement, from Dark Vision: left and right by level and by the moment each ear hears a sound, sounds behind darker. The Sound placement setting (Sound) chooses it, Steam Audio's 3D (as before) or a plain pan. It replaces the 3D sound setting.

### Keys
- Shift+Enter walks to the selected point of interest and uses it once its prompt comes up, after Grim Dark's walk-there-and-use key.
- Shift+Semicolon says the selected point of interest again from where you stand, with its sound, as Grim Dark's semicolon does.

### Sonar
- A door or exit right beside you no longer swings from ear to ear as you walk past it. Its nearest edge sits on the floor, about a metre below where you are heard from, and that height counted toward how far to the side it sounded: an edge a hand's width to your right sounded almost fully right. Left and right now follow the distance across the floor alone, in the stereo sound placement.
- A thing is heard from its part nearest you, not from its middle, as in Dark Vision: a long counter or a wide exit sounds from beside you and quickens as you near its edge, so it is heard sooner. Standing inside a thing's area (Paulownia Mall's exits are strips you walk through), its sound comes from its middle at the quickest rhythm. People and Shadows still sound from where they stand.
- Sounds always play in full. Up close, where a thing repeats fastest, a shortened form of its sound played instead, so a door's knock and the exit's and event's sounds were cut off. Now the whole sound plays every time at its own pitch, as in Grim Dark, and a long one starts again over its own tail when its rhythm is faster than it is long.
- Grim Dark's sonar sounds: exits use its dungeon entrance sound, objects its interactable sound, events its ruined shrine, Twilight Fragments its loot, and a near Shadow its enemy ping. Doors, people and shops keep their own sounds, as Grim Dark has none like them.
- Each thing keeps its own rhythm again, as in Grim Dark: things of different kinds sound independently, and only two of one kind are kept a moment apart. In 0.1.0-alpha.3 only one sound played at a time, so in a crowd every thing waited its turn and the rhythms fell into a slow queue.
- The Sonar rhythm setting is gone with the sweep rhythm; pulse is the only one.
- Every thing repeats a quarter more slowly than before at each distance: almost seven times a second at 1 m, about once a second at 10 m.

### Sound
- Stairs no longer sound like a wall. The wall tones read the bottom of a staircase as a wall right there, in either mode: the stairs up out of a Tartarus floor, and low steps such as the ones your party stands on near the top of Tartarus. They now follow the steps up.
- If you muted the game in Windows' volume mixer, starting it un-muted it a few seconds in. Your mute now stays; only a mute the mod itself left behind is lifted.
- The mod's sounds (wall tones, sonar, cues, audio description) came back only after a restart when the output device went away, or when there was none at launch, such as a Bluetooth headset that connected late. They now come back on their own within a few seconds of the device returning.
- When a movie was skipped back or forward during a description, the description stopped with a click. It now fades out under the next one.
- In stereo sound placement, something close beside you now sounds from that side: a door 1 m to your right was placed less than halfway right, less than one 10 m away.
- Things behind you are easier to tell from things ahead. In the stereo placement the darkening behind now reaches the sonar's sounds; before, most of them sounded almost the same ahead and behind. In top-down mode, sounds to the south now play lower too, with "Lower pitch behind you" on, as in the camera mode.

### Points of interest
- On a controller, holding both triggers selected the nearest point every time, so choosing a point, letting go, then holding the triggers and pressing A walked to the nearest point instead of the one you chose. Opening the layer now says your selection and keeps it; with nothing selected it still picks the nearest.
- Moving to the Events category said a story event's name twice over ("Events: Event: Fuuka"). It is now "Events: Fuuka".
- Empty spots where the game can place a character were listed as "Person" when nobody stood there (three on the dorm's third floor, a step from the hallway), and walking to one stalled. They are no longer listed.
- People in your own room were left out of the list when the desks split the floor, as in Classroom 2-F: walking from the back door to Junpei's desk, the way around led out through one door and back in through the other, so he seemed to be behind a closed door. Anyone you could see over the furniture is listed now, and walking there finds its own way between the desks: from the back door to every desk, both bookshelves and the front door's students. Only where your body truly does not fit does it say "No path, though it is in this room". A student standing by the front door no longer hides the rest of the room.
- A missing person in Tartarus is listed with their name from the police notice once the notice shows it: "Missing Person, Ayako Yoshimoto".

### Battle
- The countdown in the monorail battle is spoken: "Time left: 29 minutes 59 seconds" when it starts, the minutes left with each of your turns ("29 minutes left"), every 5 minutes, then at 1 minute, 30 and 10 seconds, and the new time whenever the story cuts it short.

### Shops
- When a script asks you to pay with your money shown (the late-night TV shopping's "Buy / Don't buy"), the price and what you have are said before the answers: "Price 2980 yen, you have 4800 yen".

### Character descriptions
- The area key (Semicolon, or both triggers and B) now describes the character talking to you while their portrait is up beside the line: how they look, the outfit the portrait shows (summer or winter uniform, casual clothes, swimsuit, yukata, combat gear and the rest) and how they stand. It follows their outfit as it changes through the year. All 155 outfits of the 53 characters with a portrait are described. Outside a conversation the key describes the place, as before.

### Fusion
- A skill change offered after a fusion (Igor: "A skill seems to be on the verge of changing...") is followed by what each skill would become: "Bufu would become Spirit Drain. Agi would become Dodge Ice". Tried in the game, with the new Persona levelling up first and without.
- Choosing skills to inherit now says how many you may take ("Choose skills to inherit, up to 2.") and counts as you choose ("chosen, 1 of 2 picks"). Taking the last one brings Igor's question at once, as before.

### The end of the game
- A save made after the credits was read like any other ("March 5, level 96"). The list now says what its row shows: "Slot 9: Makoto Yuki, Clear data, start a new game, play time 46 hours 16 minutes".
- The credits: the review key now reads the names rolling past at that moment ("Credits. Chief Designer, Yuichiro Takada, Art Director, Tomohiro Kumagai, ..."). The roll is not read by itself.
- The last choice of the ending opened with no answer picked and Enter did nothing until Left or Right was pressed. The first answer is now picked as it opens, and Enter takes it.
- On that same choice, Left or Right changed the game's answer while the mod kept reading the first one, so Enter could take an answer you never heard. The mod now follows the game's answer.

### Lists
- A "LIST" choice longer than its window (the Velvet Room's Talk, 16 topics) listed only the rows on screen as it opened: the topics further down could not be reached. The whole list is read now.

### Town map
- F (town info) now reads a destination's shops and places from the game's own list instead of the text on screen, in the order the panel shows them, with the ones closed now marked "unavailable". It is said as soon as the panel comes up or the cursor moves, without waiting for the panel's animation.

### Shopping
- The TV shopping show (Sunday afternoons, the TV in your room) has now been played through with the mod: the show, the Buy / Don't buy choice and the purchase are all read.

### Mod settings
- Letter keys no longer jump to a setting by name in the mod settings menu; they do nothing there. The arrows, Home and End, Tab and the rest are unchanged.

### Calendar
- F on a day (the part-time jobs) read only the highlighted job's description, sometimes with the day's "Nothing in particular" still fading behind it. Each job is now read by name with its place in the list and "unavailable" when that day does not take it: "Chagall Café (unavailable), 1 of 2. Serve coffee that boosts a person's charm! Time: Night ...".
- When the story moved to another day with only the time-of-day screen (the epilogue's jump to March), just "After School" was said. The new date is now read with it.

### Less said twice, fewer keys read out
- Key names are no longer part of spoken lines; F1 reads them, as everywhere else. A turn's line ends "Theurgy ready" (it was "Theurgy ready, T"), a 1 More says "Shift available" (it was "B shifts the turn to another member"), a shop's quantity opens with "How many? 1" (it was "How many? W and S change, Space confirms. 1"), and the Stats up screen no longer ends with "Space continues."
- Beside a Shadow that kept turning, "Shadow close, facing you" and "Shadow close, back turned" were said every time it turned: over a hundred times in a minute next to one that circled. Each is now said once as you close in on a Shadow; the ring that tells you a strike will connect, and whether from behind, still follows its facing all the time.
- A Shadow that chased you out of earshot and came back was treated as if it had not noticed you. It is still growled as hunting.
- After a Persona with eight skills learns one at a battle's end and you choose the skill to forget, the victory screen no longer says "Victory" again, and the Persona's "Level up!" line is read once (it came twice).
- "Theurgy obtained" no longer cuts off the line being read, and the town map's information about a place no longer cuts off the place's name.
- The victory page, a saved-game line, an opened mail and a few other lines of a menu's own can no longer be read twice in a row when nothing was pressed in between.
- A thought or notice of two pages that followed another one (Club Escapade's closed door, the dorm fridge's notice) was read whole while its first page still showed, and its second page again, as a new line, once it came up. Each page is now read when the game shows it.
- Walking to the Velvet Room from Paulownia Mall stopped in the back alley, short of the door, and needed a second press. A walk now goes on to its target after crossing into another part of the map on the way.
- An item added to a "Got ..." notice that is already up is said alone ("Got 1 Up"), not with the whole list again.
- The point of interest list keys (the bracket keys) say "Not in the field" in a menu, a conversation or a battle, where the list is not about what is on screen.

### Battle
- Shuffle Time's Persona Overstock list (a Persona card with a full stock): the game's cursor is now put on the row you focus, also after Home, End or a jump, instead of being stepped there one press at a time.
- When the game greys out commands on the battle wheel, the turn's line now says so ("Attack, Items, Guard unavailable"). It happens in a tutorial's battle and on the very last turn of the final battle, where only the Persona's skills are left and a press of Space did nothing without a word.
- Analyze now gives everything its screen shows. Besides the name, level, health and affinities, the detail buffer (Ctrl+Up and Ctrl+Down, or the right stick) reads the enemy's maximum HP and SP, its arcana, its attack type, its skills and what it drops, each only once the game itself shows it (a Shadow not yet analyzed keeps its skills unknown).
- A battle now opens with who has the advantage, as the splash on screen shows it: "S.E.E.S. advantage" when you struck first, "Shadow advantage" when the Shadow caught you. Nothing is said for an even start.
- When a Persona with eight skills levelled up after a battle and had to forget one to learn the new skill, the list of skills was not presented: only "This Persona cannot learn any more skills" was read, and Enter forgot whichever skill the game's cursor was on. The list is now a menu, as it already was with a skill card: the new skill first, then the eight slots with their costs; Enter asks "Forget ...?", and the level-up page follows.
- A physical skill's cost in the battle skill list was read as a percentage ("Akasha Arts, 140% HP") when the number is the HP it takes from that member. It now reads "Akasha Arts, 140 HP". The Persona pages keep the percentage ("22% HP"), which is what they show.

### Points of interest: what the list was missing
- The icon the game floats over a person is now read after their name in the list: "Akihiko Sanada, talked to" once you have heard what they have to say today, "Social Link" when a link can move forward, "Social Link, reversed", "hangout", "Linked Episode", "request", "study group" and "walk". A person with nothing after the name has something new to say.
- The two Twilight Fragments in the underground base of the August full moon were listed as "Something Shining", as plain objects. They are now "Twilight Fragment", with the fragment's sound on the sonar, like the ones in town.
- A missing person waiting on a Tartarus floor was not in the list at all. They are now listed under People by the game's own name for them ("Missing Person", "Stray Cat", "Old Man in Pain"), sound on the sonar as a person, and leave the list once rescued. Not yet tested in the game.
- Tartarus' Monad door ("Enter Door") was listed under Objects with the object sound. It is a way onward: it is now under Exits with the exit sound, and so are the doors inside the passage ("Exit Door", "Proceed Onward", "Go Back").
- Every Tartarus chest read "Treasure Chest". The list now tells them apart: "Treasure Chest", "Rare Treasure Chest" (the silver case under purple sparks), "Gold Treasure Chest" (the gold case; the one opened held a Diamond) and "Locked Treasure Chest, 3 Twilight Fragments", with what it costs to open. The prompt beside a chest still reads as the game shows it, "Check: Treasure Chest".
- Every Shadow on a floor read "Shadow". The game's stronger kind is now "Strong Shadow"; the rare kind that runs from you is "Rare Shadow" and the Reaper is "The Reaper" (those two not yet met in the game).

### Points of interest: only the part of the map you are in
- Some places are two areas in one map with a closed door between them, like the school's Gym Hallway and the Corridor outside it. Everything past the door was listed and sounded on the sonar, and the auto-walk to it ran into the door and said "Stuck, stopping". Things past a closed door are now left out of the points of interest list and the sonar until you go through the door's exit; then that side's things are listed and the other side's are left out.
- The exit that takes you through the door stays in the list.
- A point you selected before going through a door is no longer selected once the door is between you and it.
- A Twilight Fragment's prompt is said with its verb, "Check: Something Shining", like any other thing's. It is said again when you walk away from the fragment and come back; it used to stay silent until some other prompt had shown.
- Fixed: after a prompt went away the mod looked its thing up in a fresh list of points of interest every frame, and never stopped once that thing had left the list. It now asks the thing itself.

### Objectives
- Fixed: with two objectives on screen at once (a story objective and a Tartarus floor's "Explore the floor"), both were said again and again without end. Each line of the objective panel is now said once, when it appears.
- A fourth line of the panel ("Find a valuable treasure chest") is read too; it was below where the mod looked.

### Auto-walk: round people in the way
- Late in the story, the walk to a story event on a Tartarus landing went straight at it, into the pillar in the middle of the landing, and said "Stuck, stopping". A story trigger that floats well above its floor is now walked to by the floor under it: the walk goes round the pillar and up the ramp.
- The auto-walk's path knows the walls but not who is standing on the floor. With a student walking toward you down a hallway, it pushed into them and said "Stuck, stopping". It now sees someone in the next step of its path and steps to one side of them, then goes on.
- When it is blocked by anything else its path does not know of, it tries a step to either side before giving up. It says "Stuck, stopping" after three such steps that brought it no nearer.
- Fixed: arriving at a Social Link partner sitting at a desk (Kenji in Classroom 2-F) turned you away from them, so the Talk prompt went away and they could not be talked to. You are now turned to face them.

### Mail
- Fixed: the phone's mail list read "Mail 1" in place of the sender and subject about every other time it was opened, and a mail opened from such a list read only the sender's name, without its subject or text.
- Fixed: opening a mail read nothing at all. The sender, the subject and the mail's text are read when it opens.
- With no mail, the list says "No messages"; it also read the keys to close it, which F1 reads now.

### Town map
- Each destination says who is there now, after its name and position: the Social Links you can spend time with ("Social Links here: Kenji Tomochika (Magician), rank 1, ready to rank up") and the other characters the map marks. A link you have not started yet is listed too, as the game marks it, under the game's own name for it ("Bookstore (Hierophant)"). The game shows them as card icons; nothing read them before.

### Shops
- A row you cannot buy says why, where it said "not now": "out of stock", "carrying the maximum" (99 of it) or "not enough yen" ("Nastea, 110 yen, 3 owned, out of stock").
- A vending machine holds a few of each drink and refills once a week. Its rows say how many are left ("Fountain Dew, 110 yen, 0 owned, 2 left"); the game shows only a sold-out mark.

### Sonar: nearness is heard
- A thing repeats much faster as you close in: about once a second at 10 m, twice at 5 m, three times at 3 m, five times at 2 m and eight times a second at 1 m. It was three times a second at best and once a second at the range's edge.
- The speed goes by distance alone. It used to stretch with the Sonar range setting, so the same door at the same distance ticked slower with a longer range.
- The sounds are shorter (0.11 to 0.16 seconds, from 0.16 to 0.28), so more of them fit in a second. They still never play over one another.
- Inside 2 to 3 m a thing plays a clipped form of its sound so that it can repeat that fast: one knock, one whistled note, the higher bell strike, a puff of air, the start of the pluck.
- With many things around, the near ones keep most of their speed and the far ones wait longer. The turns used to be shared so evenly that a thing beside you in a full room repeated less than once a second.

### Twilight Fragments
- The glowing blue fragments lying around town ("Something Shining" on screen) are listed among the objects as "Twilight Fragment" instead of under the game's name. A fragment leaves the list once it is picked up.
- In Tartarus the objects list "Twilight Fragment crystal": the breakable object that always gives a fragment when struck. It was missing from the points of interest and from the sonar altogether, and it had no strike-reach ring. It has all three now.
- Both have a sonar sound of their own, so a fragment stands out from the other objects by ear: three high chimes of glass, rising, a sparkle. There is a "Sonar: Twilight Fragments" setting and a "Sonar: Twilight Fragment" row in the Sound test.

### Events: Gatekeepers and scenes you walk into
- Points of interest have a new category, Events, between Objects and Shadows: spots that start a fight or a scene when you walk into them, with nothing to press. On a Tartarus Gatekeeper's floor it lists "Gatekeeper", where the fight starts, until the Gatekeeper is beaten.
- Events have a sonar sound of their own, a quick trill between two hollow notes. They used to share the objects' plucked note. There is a "Sonar: events" setting and a "Sonar: event" row in the Sound test.
- Fixed: the sonar could tick for an unnamed event spot that the points of interest list did not have. On a Tartarus floor it sounded like an object right beside you that could not be found in the list.
- An unnamed event spot that is already finished is no longer listed.

### Less to listen to
- A battle turn opens with a shorter line: "Junpei, HP 99, SP 17. Cowardly Maya, 35%, Down, weak to Slash, Fire". The HP and SP maxima, the word "Target" and the target's place are gone from it; moving the target still says its place.
- Affinities drop the word "Attack": "weak to Fire, Ice" instead of "weak to Fire Attack, Ice Attack". "Downed" is now "Down".
- The battle skill list reads name and cost only ("Agi, 3 SP, 2 of 3"). What the skill does is one flick away: Ctrl+Down or the right stick down reads it, then the acting member's details.
- The Stats list reads each member with their Persona's name only. Ctrl+Down or the right stick down walks the Persona's stats, skills with costs and affinities line by line. This is the same details list battles have, now outside battle too.
- More lists keep their descriptions for the same details keys instead of reading them after every row: the camp menu's entries, items in the camp menu and in battle, the camp menu's skills, Equip's gear, the skills on a Persona's status page (one just learned still says what it does), the fusion skill-inheritance list and the game's Config. Backslash reads a row with its description in one go, as before. Shops, requests, the calendar, Shuffle Time's cards and event choices still read theirs at once.
- F1 mentions the details keys wherever the focused row has details.
- Choosing who gets an item, casts or receives a skill, or changes gear no longer reads each member's level.
- A skill or item that hits a whole side asks one question and says the buttons: "Use Mazio Gem on all enemies? A to confirm, B to cancel." It no longer says "Choose target", every name on that side and "1 of 1"; each hit says who it landed on, as before. F1 there reads the same two buttons.
- The mod settings are in five categories instead of one list of 27: Exploring, Sonar, Sound, Dialogue and movies, Controls and help. Tab and Shift+Tab, Page Down and Page Up, or RB and LB change category.
- Mod settings: every setting says what it does, read with the row after its value and position. No extra key is needed.
- Mod settings: a new Sound test category. Space or A on a row plays one of the mod's sounds, and the row says what the sound means: the sonar's five sounds, a sound from behind you, the Shadow's growl, alarm and lost-you sound, the strike-reach rings, the four wall tones and the controller layer's tick.
- Mod settings: pressing on at the first or last row says the row again without the cursor sound, as the game's menus do.

### Removed
- The beacon (the chirp toward the selected point of interest), its setting and its key, Shift+Semicolon. The sonar already marks the selected point, and the auto-walk takes you there; the beacon was one more sound on top of them.
- The short tick that marked the selected point of interest among the sonar's sounds. The selected point still always has a place among them, and still plays its sound once when you land on it in the list.
- The nearby chimes and their setting. The sonar's sounds are what tell you something is near; with the sonar off, nothing plays in their place.
- "Beeps and chimes volume" is now "Shadow sounds volume": it sets the Shadow cues and the controller layer's tick, which is all that is left on it. Your saved value is kept.

### Fixes
- After Shuffle Time, enemies finished by an All-Out Attack are no longer read as healed, down and defeated a second time.
- On a controller, moving to the first or last target on the command wheel sent its line to the screen reader twice.

## 0.1.0-alpha.3

### Sonar (new)
- Every point of interest near you now repeats its own sound from where it is, faster and louder the closer it is: exits a rising breath of air, doors two knocks, people a two-note whistle, shops a small bell, objects a plucked note. On by default; F3 (both triggers and R3 on a controller) turns it on or off.
- It works with the points of interest list: the point you selected is marked by a short tick before its sound and always has a place among the sounds, and each point you land on in the list plays its sound once from where it is, however far.
- New mod settings: Sonar, Sonar plays (everything nearby, the list's category only, or the selected point only at any distance), Sonar range, a switch for each kind (changing one plays its sound), and Sonar volume.
- It reaches 10 m unless you change it (up to 40), and a thing sounds the moment it comes into range.
- Its sounds take turns: one at a time, each after the last has finished, the most overdue first, so they never play over one another however many things are near.
- The nearby chimes now play only while the sonar is off.

### Menus
- What a menu presses in the game for you (stepping the game's highlight, the confirm) now goes out on the device you pressed: a key for the keyboard, a button for the controller. It used to follow whichever device had stirred last, so a controller's stick resting near its edge could turn a keyboard confirm into a controller press.
- Returning to the title from System no longer reads "Menu, System, 9 of 9" again after you confirm.
- Rewind: you can now go back to any day in the list. The game's cursor did not follow the focus, so only the day the list opened on could be confirmed.
- Rewind: the list waits for its opening animation like the other menus, and nothing is read again behind the fade after you confirm a day.
- A prompt such as "Check: Dorm Register" is no longer said behind the black screen while a rewind or a load takes you away.

### Shadows in Tartarus
- The Shadow's growl is heard from 30 m instead of 15, is louder at a distance, and is pitched where headphones carry it. A Shadow above or below you is no longer left out, which could keep one silent until it was on you.
- The Shadow's growl is now a longer, rattling snarl and repeats faster: every 0.8 seconds at 30 m, running together into one unbroken snarl beside you.
- Strike reach: while a Shadow is inside the reach of your strike, a quick ting of steel repeats fast (about six a second, stopping the moment you leave the reach) in the middle of your head (it is about you, so it has no direction), so you know the attack will connect before you swing. It is read from the game's own hit area. Behind the Shadow, the ring is the two quick ticks that mean the strike brings the advantage; those used to rely on an estimate of the distance.
- A Shadow that notices you sounds a harsh two-note alarm from where it is, and its growl is higher, louder and faster while it hunts you. Two soft falling notes mean it has lost you.
- The strike-reach ring also plays for a breakable object while your strike would break it. A Shadow in reach takes the ring first. Like the other Shadow cues it needs the Shadow alerts setting on.

### Exploring
- Pushing the controller's left stick stops the auto-walk, as a movement key already did on the keyboard.
- The auto-walk finds the way in to a thing that stands inside something solid, such as a Tartarus teleporter between its pillars: it checks which sides the hero's body can come in from, walks round to the nearest and goes straight in. It used to circle the thing a sixth of a turn at a time, which could miss every gap and end in "Stuck".
- Exits are said by name alone: "Iwatodai Station", not "Iwatodai Station exit", which was taken for the way out of the place.
- Prompts say "Go to" only before a place an exit leads to. A prompt that already says what you do, like "Enter the Velvet Room", and a device you operate are said by name alone.
- The auto-walk ends when a dialogue or menu comes up, instead of walking on into a way the game has just turned you back from.

### Sounds
- A sound with a place in the world now stays at that place while it plays: the sonar's sounds, the beacon, the Shadow cues and the nearby chimes shift in your ears as you walk or turn the camera during them. Each used to stay where it was heard when it started.
- None of the mod's field sounds play in a battle, a story scene, a conversation, a menu or shop, behind a faded-out screen, or while the mod's settings are open. The wall tones and the nearby chimes used to go on through battles and scenes; the wall tones, the sonar, the chimes, the Shadow cues and the beacon now all follow one rule.
- The mod's plain beeps are replaced by sounds made to match the sonar's. The beacon is a short rising chirp, the Shadow pulse a low, rough growl, the "strike from behind" cue two quick high ticks, and the controller layer's tick is softer.
- A nearby chime is now its kind's sonar sound, played once, instead of a beep at one of five pitches.

### Battles
- The hero's level-up page on the victory screen no longer reads the equipped Persona and its level. Among your new level, HP and SP it sounded as if the Persona had levelled too. A Persona that does level up is still announced on its own line.
- The target no longer wraps around on the command wheel or in Analyze. At the first or last enemy, a further press says who you are still on, so you can tell the leftmost from the rightmost.
- A skill or item that hits a whole side is now one choice in the target list: "All enemies" or "All allies" with their names, instead of a single enemy's name.
- Damage or healing on the one target you chose yourself is said as the number alone: "14 damage", "healed 53". The name stays wherever you did not pick the target: enemies' and allies' own actions, anything that hits several, and an attack sent back at you.
- Enemies finished by an All-Out Attack are announced as defeated when the battle is won, not after Shuffle Time.
- Rush is announced: "Rush" when you turn it on, "Rush off" when you stop it or the game ends it, as a boss's mid-battle lines do. It was silent.
- The word the game shows beside a hit is said: "Weak", "Critical", "Resist", "Miss" or "Block", followed by "on" and the name unless it is the one target you chose. A miss or a blocked attack used to say nothing at all.

### Keys (F1)
- On a Tartarus floor, F1 now also names Auto-Recover (Y, or RB on a controller) and Navi (N, or View).
- F1 on a dialogue choice list names its keys. It said "No keys to tell here".
- The Auto-Recover tutorial names Y on the keyboard, not E.

### Game over
- The poem before the choices is read: "Game Over", then its four lines as the game brings them in. That stretch was silent, apart from your fallen allies' HP being read out, which is gone.
- Confirm during the poem skips the rest of it and goes on to the choices. The game itself only finishes one line per press.
- Each choice is followed by its own description. The wrong one was read first and then corrected, and a description could repeat or follow you to the next choice.
- The choices are announced once the game takes input on them. They were announced a moment early, so a confirm pressed at once was lost.

### Victory screen
- The screen no longer waits for the game's animation. The summary is read at once, your confirm brings the level-ups straight away, and a confirm with nothing left to hear takes you through the rest of the animation to the next page that is yours to read.

### Shuffle Time
- Each card now says what its face shows before its effect: "Fool", or a suit card's suit and number such as "Wands 1".

### Velvet Room
- A Persona's status page in registration and in the compendium is read again. It was silent: the list behind it kept the focus. The page now opens with what confirming does, "Register this Persona?" or "Summon this Persona?", before the Persona's name.

## 0.1.0-alpha.2

### Stability
- The mod now checks which version of the game it is running on. On anything but the current Steam version, such as the demo, it says so and turns its menus off, because reading them there caused crashes and frozen games. Messages and the field still work.
- Menu lines no longer repeat by themselves. A line is not said again until you press something or something else speaks, and holding a key at the end of a list stays quiet.
- Holding a confirm button now counts as one press.
- Quitting the game no longer makes the mod say false things, like "April 1" and every Social Link reversed, or fault on the way out.

### Battles
- New: anyone in focus says their ailments with their health, such as "Maya, 96%, Downed, Poisoned".
- New: a details list for whoever is in focus. Ctrl+Down or the right stick down moves through it line by line, and Ctrl+Up or the stick up goes back. It holds name and level, HP, SP, ailments and buffs with their turns, guarding, the affinities you have found, and for a party member their Persona, stats and Theurgy gauge.
- Your first target move on a battle's first turn is no longer lost.
- With one enemy left, pressing left or right says who it is.
- A skill, item or Guard you chose yourself is no longer read back. What enemies, and members acting on their own, do is still read.
- A false action after an enemy's Guard is gone, and a counter now names the character who countered.
- Several weaknesses are separated by commas, and affinity lines no longer end on a missing attack name.
- Party members' levels in battle are now correct.

### Victory screen
- "Victory" now waits for the last blow's news instead of cutting it off.
- The EXP, the money and each item are now their own lines, read in turn, and you can go back through them with the arrows.
- Level-ups that slide in no longer move you off the line you are on.
- A Persona's status page reads its level, the skill learned and the stats that rose.
- The hero's level-up page is read again after a notice cuts it off, and a press stops the reading without carrying into the next battle.
- A member's max HP and SP are no longer read at level-up, because the numbers were out of date.

### Menus
- Menus now wait for the game's opening animations. A menu speaks once it can take input, and presses made before then are dropped, as the game drops them.
- Titles such as "Skills" and "Choose target" are no longer cut off.
- Fusion Search and Special Fusion make one tick per move instead of two.
- Config reads a new list once, from the right row.
- Equip: the hints and the details view's scroll arrows now match the game.

### Exploring
- The party's voiced chatter is no longer read over the voices, so it stops cutting off lines like "Thebel, floor 4". This includes the Reaper's warning, which you still hear from the game. A line with no voice is still read.
- Camp menu tabs, such as Consumable Items, are no longer announced as objectives.

## 0.1.0-alpha.1

The first public release. This is an alpha: expect bugs, and please report them.

- Speech for dialogue, choices, notices, menus, battles, shops, Social Links, the Velvet Room, calendar, mail, saves and more, through NVDA, JAWS or Windows speech.
- Every menu is navigable with the arrow keys or D-pad, with positions, descriptions and type-ahead where it applies. The game's highlight follows.
- Getting around: points of interest, auto-walk, a guidance beacon, nearby chimes, wall tones and Shadow alerts, with optional 3D sound for headphones.
- Written descriptions of every area, following time of day and season.
- Audio description for all 42 animated story movies, by a separate narrator voice.
- Spoken descriptions of story cut-ins and full-screen pictures.
- Full controller support for the mod's keys: hold both triggers.
- A settings menu on F2, or both triggers and View.

See [KNOWN_ISSUES.md](KNOWN_ISSUES.md) for what is missing or untested.
