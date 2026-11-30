# Overnight report: accessibility gaps and faster screen checks (2026-11-30)

All work is on the branch `a11y-audit`, in small commits, not pushed. `main` is untouched.

## The short version

The mod already had a reader or menu for every base-game screen a player navigates. The gaps were inside screens:
a value cut short, a row reading an old value, a mark the game shows that the mod didn't say, a number missing from
a question. Of about 25 candidate gaps, 2 turned out not to be gaps, I fixed 12 (in 11 changes: Quest's covers two),
and the rest are written up below with the reason.

The dev server can now open most screens directly (Config's Sound tab in about 2 seconds, a shop in about 7), walk
any menu and list what the mod would say for each item with problems flagged, show shown text next to spoken text,
and run a batch audit that writes one report.

## How I worked

I read the game's UI classes, Blueprints and native code against `src/`, split across four research passes (all
screens; Config row by row; out-of-battle menus; battle and events). Then I checked each candidate in a dev game
(slots 9 and 13, never saved), fixed what was real, heard the fix in the game where I could, and committed it.

Two of the audit's claims turned out wrong when checked live, which is why I didn't fix anything from code reading
alone where I could test it: Config's Change Difficulty reads "Peaceful" (the audit expected a bare number), and the
key-capture "press a key" prompt is read in full.

The full per-screen table is docs/accessibility-coverage.md.

## What I fixed

Each of these is in CHANGELOG.md's Unreleased section, worded for players.

- **Config, Sound Output** said the game's cut label, "Headphones (...". It now reads the device's whole name, the
  way the game draws it on the focused row. Heard live.
- **Config, rows a change moved** read their old value. After switching Graphics Quality to Middle, Shadow Quality
  still said "High". Every row is now read again when the focused value changes, and the others one a frame in turn
  (for Restore defaults). Heard live both ways.
- **Closing Config back to System** said "Dorm Register", the field prompt behind the camp, in the one frame between
  the two menus. The field's readers now rest while any game pause (camp, town map, log) is up. Heard live.
- **Mail list** said "new" on a just-arrived text, but nothing told an unopened older text from a read one. It now
  says "unread" on a text not opened yet, as the game shows with a closed envelope.
- **Elizabeth's locked requests** read "question mark" six times (the game's "???"). They now say "Not yet available".
- **Quest in the camp** now says each tab's name when you switch with Q and E, and each request says its number (the
  game's No. column).
- **Shop questions** said only "Is this what you want?" or "Sell it?". They now name the item, count and total: "Is
  this what you want? Medicine, 2, 1400 yen". Heard live for buying.
- **The total damage panel** (the number in the corner after an All-Out Attack) was never said: the mod skipped every
  damage popup with no unit. It now says "1234 damage in all". Heard live by calling the game's own panel function.
- **Battle Tactics** now says "Escape, already requested" after you choose Escape, as the game marks the row. Heard
  live.
- **Enemies joining a battle** (a summon, reinforcements, the next wave) were silent. They now say "Joining the
  battle: ...". Checked that a normal battle start says nothing extra.
- **Save list numbering** now uses each slot's own number. With Network Functions on, the list starts with a network
  save and every slot after it was read one number too low. That slot is now "Network save".

## What is still missing, and why

- **The Persona lore page.** Each Persona has a lore paragraph (PersonaStatusCommentarySeq, text from BMD_PersonaHelp),
  and nothing in the mod reads it. I couldn't find the key that opens it on the camp's Persona page. The mod takes F
  there to re-read the row (blocks_status in camp_persona.cpp), and F may be the game's key for this page, so the mod
  might be what hides it. Next step: on the camp Persona page, let F through to the game once and see whether the
  lore page opens; if so, read BMD_PersonaHelp's page for that Persona while it is up.
- **The incense stat-up page** (PersonaStatusParamUpSeq, made when an incense is used from Item) is not referenced by
  skill_learn.cpp, which reads every other step of the status page. Not reached live: it needs an incense item.
- **Assist (F / RB) in battle.** The game opens the suggested skill, item or Shift with its cursor on the suggestion,
  and the mod reads that row like any focus, so nothing says it is the navigator's suggestion. Assist did nothing in
  the April battle, so I couldn't confirm a fix. Next step: in battle_menus.cpp, when a list opens straight after
  state 13, say a short "Suggested" before the focused row.
- **Request sort and the compendium filter.** The sort key on Elizabeth's list and the compendium's "registered only"
  filter change the list with nothing said. The game state that holds each was not found in the time I had (the
  starting points are noted in the coverage doc).
- **Which answer a system yes / no question starts on.** The mod reads the question and both answers but not which
  one is selected first; msg.cpp has a TODO for the window's own yes / no flag, which is still to be found.
- **Victory screen details.** An ally's level up says the level, not their stat gains, and the Persona status states
  of the results (5 and 6) are not modelled. Not reached live.
- **Tutorial pictures and story still images** are not described. That needs a description table like the scene
  pictures have, which is writing work rather than a fix.
- **Unsure, not confirmed:** whether the DLC notices and the online connection status show text the mod should read,
  and whether the Tartarus terminal's "You are here" is the current floor or the highest one reached.
- **Episode Aigis** items (its unknown-date saves) were left out, as CLAUDE.md asks.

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
text, apart from Elizabeth's six locked requests being identical (they are identical in the game too). Camp Quest
was locked on that save, the Velvet Room played its first-visit scene, and the antique shop is closed at night.

## What I need you to test

Things I changed but couldn't hear in the game:

1. **Sell an item** in a shop: the question should say "Sell it?" with the item, count and total.
2. **An All-Out Attack**: the total in the corner should be said as "... damage in all" after the per-enemy damage.
   I triggered the panel directly; I couldn't confirm which attacks show it.
3. **A summon or a second wave**: "Joining the battle: ..." once, with the right names.
4. **Quest in the camp, once Missing Persons is open**: Q and E should say "Missing Persons" or "Elizabeth's requests"
   with the first row.
5. **Mail**: an older text you haven't opened should say "unread"; one you have read should not.
6. **Network Functions on**, then the save or load list: the first row should be "Network save", the rest numbered
   as on screen.
7. **Config, Restore defaults** on a tab where several values change: moving to a changed row should say its new
   value.

And from the stuff I couldn't reach: whether F on the camp's Persona page is the game's lore key (see above).

## Decisions for you

- **"Not yet available" for a locked request.** The mod had copied the game's "???" on purpose. Screen readers say it
  as "question mark", so I changed it, but it is a departure from reading game text verbatim. Revert commit 5b632d62
  if you prefer the old way.
- **Shop questions now carry the deal.** The buy question follows the quantity step that already said the total, so
  for buying this repeats it once. I kept it because a player who comes back to the question needs it.
- **New words** fall back to English in the other 12 languages until translated: "unread", "Not yet available",
  "already requested", "Joining the battle: {}", "Network save".

## Notes

- CLAUDE.md says to work and commit on `main`; your goal said a new branch, so I followed the goal. The branch was
  cut from `main` at 75b0a76a and the checkout is back on `main`.
- Dev games only: I backed up your GameUserSettings.ini first and checked it at the end. No save was written. Calling
  the Velvet Room's command from the dorm crashed one dev game (that is why shops and the Velvet Room now travel to
  their own field first). I also started `p3.py flow sleep` by mistake once and killed that game straight away.
- The old `/ue/call` route faults (caught, no crash) while printing a call's results; the call itself runs. It is a
  dev-tool bug in its output formatting, not touched here.
