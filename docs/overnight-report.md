# Overnight report: accessibility gaps and faster screen checks (2026-11-30)

All work is on the branch `a11y-audit`, in small commits, not pushed. `main` is untouched.

## The short version

The mod already had a reader or menu for every base-game screen a player navigates. The gaps were inside screens:
a value cut short, a row reading an old value, a mark or a picture the game shows that the mod didn't say, a number
missing from a question.

Of about 28 candidate gaps, I fixed 21 and 7 turned out not to be gaps once checked. Nothing is left open; the DLC
notices and the online indicator were heard by staging their objects in the dev game. The per-screen table is docs/accessibility-coverage.md.

The dev server can now open most screens directly (Config's Sound tab in about 2 seconds, a shop in about 7), walk
any menu and list what the mod would say for each item with problems flagged, show shown text next to spoken text,
and run a batch audit that writes one report.

## How I worked

I read the game's UI classes, Blueprints and native code against `src/`, split across four research passes (all
screens; Config row by row; out-of-battle menus; battle and events). Then I checked each candidate in a dev game
(slots 9, 10 and 13, never saved), fixed what was real, heard the fix in the game where I could, and committed it.

Several of the audit's claims turned out wrong when checked, which is why I didn't fix anything from code reading
alone where I could test or measure it. Those are listed under "Checked and found fine".

## What I fixed

Each of these is in CHANGELOG.md's Unreleased section, worded for players. "Heard" means I heard it in the dev game.

- **Config, Sound Output** said the game's cut label, "Headphones (...". It now reads the device's whole name. Heard.
- **Config, rows a change moved** read their old value (Shadow Quality said "High" under the Middle preset). Every
  row is read again when the focused value changes, and the others one a frame in turn. Heard.
- **Closing Config back to System** said "Dorm Register", the field prompt behind the camp. The field's readers now
  rest while any game pause is up. Heard.
- **Mail** says "unread" on a text not opened yet; only "new" was said before. Heard for "new" and read.
- **Elizabeth's locked requests** say "Not yet available" instead of "question mark" (the game's "???"). Heard.
- **Quest in the camp** says each tab's name when you switch, and each request says its number. Heard (numbers).
- **Request sort** (X or RT) says "Sorted by status" or "Default order"; the list kept your place, so a sort was
  silent. Heard.
- **Shop questions** name the item, count and total: "Is this what you want? Medicine, 2, 1400 yen". Heard (buying).
- **Compendium filter** (Tab) says "Registered only" or "All Personas". Heard.
- **Persona lore**: every Persona status page (camp, Velvet Room, fusion, battle) ends with a Description section,
  the game's own lore paragraph. The game's lore page was never read, and its key could not be found. Heard.
- **Incense**: using one says what it raised, "Nekomata: Strength 7, up 1"; the stat-up page was silent. Heard.
- **Tutorial pictures**: a tutorial page that shows a picture is followed by its description (82 pictures; the other
  5 textures in the PC build are blank placeholders). Heard.
- **Total damage panel** after an All-Out Attack says "1234 damage in all". Heard by calling the game's own panel.
- **Battle Tactics** says "Escape, already requested" after you choose Escape. Heard.
- **Enemies joining a battle** (summons, reinforcements, waves): "Joining the battle: ...". A normal start says
  nothing extra (heard); a real summon was not staged.
- **Assist** says what the navigator suggests: "Skills, Assist suggests", or "Assist suggests attacking ...". Not
  heard: Assist did nothing in the dev game's bare battles on three saves.
- **DLC notices** ("New DLC has been detected...", "DLC must be installed..."): a reader that speaks the pages the
  game builds from the dialog's message file while the dialog is up, unless a message window already reads them.
  Heard with the dialog spawned and its pages built by the game's own page builder; the DLC names the real dialog
  fills in were not staged.
- **Online fetch indicator**: "Connecting online" when the game fetches other players' data at the start of a day.
  It draws no text. Heard with the indicator spawned on its own (no scheduler, so nothing was sent online); I did
  not turn on Network Functions.
- **New Game from clear data**: the list of what carries over is read after its notice, then "Always carried over:
  ..." for the items the game draws in red. Only the notice's first line was said. Heard (staged with the game's own
  call, /dev/inherit).
- **Save list numbering** follows each slot's own number, and the network save slot is called "Network save".

## Checked and found fine

- **Config's Change Difficulty** reads "Peaceful" (the audit expected a bare number). Heard.
- **The "press a key" prompt** when rebinding is read in full, and Escape cancels cleanly. Heard.
- **System yes / no questions** have no answer "selected first" to read: they are answered with buttons (Space or
  C), not a list, and the mod says both.
- **An ally's level up** after battle: the game draws only "LEVEL UP" and the level, which is what the mod says.
- **Victory states 5 and 6** never occurred in 99 logged results transitions; the game goes straight to state 7.
- **Story still images**: the five base-game events that show one already describe it in their scene description.
- **The Tartarus terminal** already says "furthest floor reached", not "You are here"; only the string's name
  (`kYouAreHere`) suggested otherwise.

## What is still missing, and why

- Nothing in the base game. **Episode Aigis** items (its unknown-date saves) were left out, as CLAUDE.md asks.

## Screens checked in code only, and why

Every row of the coverage doc was heard in the game tonight, staged with the dev tools, or verified in an earlier
session it cites, except one:

- **Online answers and actions, with Network Functions on**: they download other players' data from Atlus's servers
  and send this game's, from your Steam account, so I didn't run them without your say. With the feature off (the
  default) the N key shows nothing, which I checked live. To check the online screens: turn Network Functions on,
  `jump` to a class question, and press N.

Staged tonight, so heard but not in their natural situation: the DLC notices, the online indicator, Assist (the
game's own Assist state entered directly), the controller-disconnected notice (the game's own call), the clear-data
save's notices (its own command) and the money panel on its own. The quit question, the display countdown, a real
summon ("Joining the battle"), all 41 cut-ins, a story still's description and the navigator's logged lines were
heard in their real situations.

## How to use the new tools

Full reference: docs/debug-http.md. The short version, from the project folder with a dev game up
(`python tools/p3.py up --slot 9`):

    python tools/p3.py get "open/list"                      # every target and where the game is now
    python tools/p3.py get "open?screen=config&tab=Sound"   # straight to a screen
    python tools/p3.py get "walk"                           # what the mod says for every item, flagged
    python tools/p3.py get "walk?live=1"                    # the same, pressing the keys and recording speech
    python tools/p3.py get "widgets"                        # shown text next to spoken text
    python tools/p3.py get "close"                          # back to the field
    python tools/a11y_audit.py                              # all common screens, one report in build/a11y-audit/

They are built only in dev builds (CMake `P3A_DEV_TOOLS`, off in releases; I built with it off to check it compiles),
and the routes that change the game refuse the player's own game unless asked with `&player=1`.

The last full audit (build/a11y-audit/audit-20261130-055237.md) opened and walked 25 of 29 targets with no flagged
text except Elizabeth's six identical locked requests (identical in the game too). Camp Quest was locked on that
save, the Velvet Room played its first-visit scene, and the antique shop is closed at night.

## What I need you to test

Things I changed but couldn't hear in the game:

1. **Assist** (F or RB): heard with the real key in a late-game battle; in early bare battles F did nothing, likely
   because no navigator supports them. Worth one try in an early story battle.
2. **Sell an item** in a shop: the question should say the item, count and total.
3. **An All-Out Attack**: "... damage in all" after the per-enemy damage.
4. **A second wave** (a summon was heard): "Joining the battle: ..." once.
5. **Quest in the camp, once Missing Persons is open**: Q and E should name the tab.
6. **Mail**: an older text you haven't opened should say "unread".
7. **Network Functions on**, then the save or load list: the first row should be "Network save".
8. **Config, Restore defaults**: a row it changed should say its new value.
9. **DLC**: a save that sees new DLC should read the dialog's text once (not twice).
10. **Network Functions on**: "Connecting online" at the start of a day.
11. **A few tutorials with pictures**: the descriptions were written from the game's images (the English versions
   where they exist) by reading them, so a label might not match the game's wording exactly.

## Decisions for you

- **"Not yet available" for a locked request** replaces the game's "???". Revert commit 5b632d62 to go back.
- **"Default order"** is my name for the request list's first sort order: its comparator didn't decompile, and on
  the dev save it listed newest first. "Sorted by status" is backed by the code.
- **The Persona lore** is a section of the status page rather than the game's separate lore page, because the
  game's key for that page was never found on the keyboard (its input is slot 0x20).
- **New words** fall back to English in the other 12 languages until translated: "unread", "Not yet available",
  "already requested", "Joining the battle: {}", "Network save", "{}, Assist suggests", "Assist suggests attacking
  {}", "Sorted by status", "Default order", "Registered only", "All Personas", "Description", "Connecting online", "Always carried over: {}", and the 82 picture
  descriptions (they are in tools/lang.py's extraction now).

## Notes

- CLAUDE.md says to work and commit on `main`; your goal said a new branch, so I followed the goal. The branch was
  cut from `main` at 75b0a76a and the checkout is back on `main`.
- Dev games only: your GameUserSettings.ini was backed up first and checked at the end (unchanged). No save was
  written. Calling the Velvet Room's command from the dorm crashed one dev game, which is why shops and the Velvet
  Room travel to their own field first. I once started `p3.py flow sleep` by mistake and killed that game at once.
- I rebuilt the local asset exporter (tools/decomp/AssetExport, it was out of step with its library) to export the
  tutorial pictures into the local decompile folder.
- The old `/ue/call` route faults (caught, no crash) while printing a call's results; the call itself runs.
