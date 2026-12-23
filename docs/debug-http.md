# Dev server: reaching and checking screens fast

The mod's dev server (src/devserver.cpp) answers plain-text HTTP on 127.0.0.1 while a game runs with `P3A_PORT` set
(`python tools/p3.py launch` / `up`, port 8793). `/help` lists every route. This page covers the routes for reaching
any screen in seconds and checking what the mod says on it, from src/devtools.cpp.

## Who gets them

- **Built only in dev builds.** CMake option `P3A_DEV_TOOLS`: on by default, off when `P3A_VERSION` is set (a release).
  `tools/package.py` also passes `-DP3A_DEV_TOOLS=OFF`. Without it the routes do not exist.
- **Only with the dev server.** A Steam launch never starts the server.
- **Not in the player's game by accident.** The routes that change the game (`/open`, `/close`, `/walk?live=1`,
  `/menu/pick?enter=1`, `/dev/flag` or `/dev/count` with `v=`, `/dev/event`, `/dev/spawn`, `/dev/destroy`,
  `/dev/bmdpage`, `/dev/disconnect`, `/dev/inherit`) answer 403 in a game launched without
  `P3A_NOFOCUS` (`p3.py play`, the player's own) unless the request adds `&player=1`. Read-only routes work anywhere.

From git bash, call routes through p3.py without the leading slash: `python tools/p3.py get "open?screen=config"`.

## Extended movie preview

In a dedicated `P3A_NOFOCUS` dev game with English voices, `/ad/extended?arm=1` prepares a single playback of
movie 8. It requires three local files beside the dev DLL in `extended/`, all named `MS_Event_Main_140_170_M`
with suffixes `.wav` (mono narration), `.stereo.wav` (retimed movie sound) and `.holds` (one pair per line,
original picture position and extra duration in 48 kHz sample frames). Keep these files out of assets and Git.
The two tracks must have equal duration, the original 3,095,904 frames plus the sum of the holds.

From the idle title save list, `/flow/run?cmd=MOVIE_PLAY&args=8` starts the movie without loading a save.
Use `/ad/extended` for progress. During an automatic hold the picture stays still and the audio continues.
`?pause` toggles a manual pause of both. `?stop` cancels the preview and returns control to ordinary descriptions.
Completion reports the sample count and the largest clock difference while the picture was moving.
The preview is off by default and excluded from release builds.

### Screen reader pauses

`/ad/fade?arm=1` selects a separate one-shot version of movie 8 for a dedicated dev session.
It uses native movie audio and the same description boxes as 3D scenes. The picture and sound
pause together. The screen reader reads each page and waits for Enter, Space or controller A.
Review repeats the current page. Confirm during speech stops the reading and continues the movie.
This preview always waits for confirmation and omits the usual page sounds.

The local `extended/pages/beach.txt` has one line per page with the pause position, outgoing fade
duration, incoming fade duration (all in seconds) and text, separated by spaces. Each page has two
short stereo transitions, `N.out.wav` and `N.in.wav`, numbered from zero. These stay out of the repo.
Use `/ad/fade` for the movie clock, confirmed page count, current box and volume multiplier.
`?confirm` and `?review` operate on an open box only. `?stop` returns to ordinary playback.
The two previews cannot be armed together.

## Open a screen: /open, /open/list, /close

`/open/list` prints every target, the state it starts from, and where the game is now (`field`, `title`, `message`,
`busy`, or a screen id).

`/open?screen=NAME` gets there through the game's own commands and menus: it presses Tab for the camp, picks menu
items by their label (Enter through the mod's own focus), runs flowscript commands (`/flow/run`), travels to the
field a command belongs to, and waits until the screen is the current one. It answers how long it took and each step.

    python tools/p3.py get "open?screen=config&tab=Sound"      # Config, straight into the Sound tab (about 2 s)
    python tools/p3.py get "open?screen=camp_item"
    python tools/p3.py get "open?screen=item_shop"              # travels to Paulownia Mall first (about 7 s)
    python tools/p3.py get "open?screen=social_link&id=1"       # a Social Link page by arcana id
    python tools/p3.py get "close"                              # back to the field

Parameters: `tab=` a label on Config's tab list; `id=` for the targets that take one (`social_link`, `tutorial`,
`dictionary_term`, `get_item`, `picture`, `battle`); `timeout=` seconds (15). A target that starts from the field
refuses (409) anywhere else: `/close` first.

Targets: the camp root and each submenu (`camp_item`, `camp_skill`, `camp_equip`, `camp_persona`, `camp_stats`,
`camp_quest`, `camp_social`, `camp_calendar`, `camp_system`), `config` (with `tab=`), `tutorial_list`, `dictionary`,
`save_list` and `load_list` (the lists only: never confirm a slot), `title_menu` and `title_load` (from a fresh
launch's boot screens), `calendar`, `mail`, `town_map`, `velvet`, `velvet_requests`, `missing_persons`, `item_shop`,
`weapon_shop`, `antique_shop`, `social_link`, `tutorial`, `dictionary_term`, `name_entry`, `get_item`, `money_panel`,
`picture`, `credits`, `battle`.

`/close[?max=16]` presses Escape on a screen and Enter on a message page until the field takes input again. A shop or
the Velvet Room is left between fields when its door's script is skipped (the script would `CALL_FIELD` back to the
door); `/close` runs that way back for the last target `/open` opened.

What to know:
- Shops and the Velvet Room run their command from Paulownia Mall (field 103 101), as their door scripts do. Called
  from the dorm, `CALL_VELVET_ROOM_LV` crashed the game.
- The Velvet Room's first visit plays its scene: the target can end on a notice instead of the menu.
- The antique shop refuses at night (a message, then nothing).
- `battle` is a bare `CALL_FIELDBATTLE`: never on a Tartarus floor, and relaunch (`p3.py up`) between two of them.
- Loading a save is not a route: `python tools/p3.py up --slot N` reaches a slot's field in about 10 s (the save
  list's confirm needs the window focused, which p3.py does).

## What the mod says: /walk

`/walk` lists every item of the current menu the way the mod speaks it: the line a Down press onto it says, its
position, whether Enter or Left / Right do something of the mod's own, and flags:

| Flag | Meaning |
|---|---|
| `empty` | The item says nothing |
| `placeholder {0}`, `placeholder %s` | A format slot the text never filled |
| `raw id ITEM_NAME_01`, `raw id 0x1F2` | An identifier where a name should be |
| `markup <...>` | A tag left in the text |
| `null word None` | A missing name ("None", "null"); can also be the game's own word |
| `unknown ???` | The game's "???", which a screen reader says as "question mark" |
| `cut short ...` | A label the game cut to fit its box ("Headphones (...") |
| `asset path` | A path to a game file |
| `duplicate of #n` | Same label as an earlier item in the same list |
| `value row says no value` | A setting row whose value part is empty |

    screen=config
    -- stop cfg.1.31.Master Volume
    > 1. Master Volume, 100, 1 of 5, Change all volume settings  [value, details]
      ...
      5. Sound Output, Headphones (USB-C to 3.5mm Headphone Jack Adapter), 5 of 5, ...  [value, details]
    == 5 items, 0 flagged

`?format=tsv` gives the same as tab-separated rows. On a screen with no menu (a reader such as a notice) it says so
and prints what the review key would read.

`/walk?live=1[&max=120]` presses the keys instead: Home, then Down until the focus stops moving, in every Tab-stop,
and records what was really spoken on each landing (so a live part, a description that arrives late or a line the
navigator drops shows up). Only moves: no Enter, no Left or Right (they would change a setting). The focus goes back
where it was. About 0.1 s a key.

The fast walk composes each line from the menu's graph, the same function the navigator speaks with, so it is exact
for what a move would say, but it cannot see speech from elsewhere (a message window, a reader). The live walk sees
everything, slower.

## Shown next to spoken: /widgets

`/widgets` lists the UMG widgets in the viewport and their visible text, the text the game drew this frame through
its native font routines, and then every shown line that no spoken line covers: the walk's lines, the screen's review
text and the last 30 spoken lines (`?speech=N`). `?tree=1` adds each widget tree with classes and hidden parts.

Most of P3R's menus draw their labels as pictures, not text: for those `/widgets` sees little, and `/walk` is the
check. What it catches well is text the game does draw: descriptions, numbers, names beside a list.

## Pick an item: /menu/pick

`/menu/pick?label=Text[&enter=1]` focuses the current menu's item whose label is `Text` (an exact match, else the first
that contains it) and, with `enter=1`, confirms it once the game's cursor is there. `/open` is built on it.

## Story state: /dev/flag, /dev/count, /dev/event

    python tools/p3.py get "dev/flag?id=0x20000062"          # read a flag
    python tools/p3.py get "dev/flag?id=0x20000062&v=1"      # set it (BIT_ON; v=0 BIT_OFF), then read it back
    python tools/p3.py get "dev/count?id=351&v=1"            # SET_COUNT, then GET_COUNT
    python tools/p3.py get "dev/event?major=310&minor=10"     # CALL_EVENT; &cmm=1 for CALL_EVENT_CMM

Start an event from a settled field. Dates, money, items, ranks and any other state: `python tools/p3.py jump --set
key=value ...` (tools/jump.py), which runs the same flowscript commands through `/flow/run`.

## Stage a screen's objects: /dev/spawn, /dev/destroy, /dev/bmdpage

    python tools/p3.py get "dev/spawn?class=AddContentDialog"                      # any actor class the game has loaded
    python tools/p3.py get "dev/bmdpage?name=BMD_AddContent_Message&dialog=3"     # build a page as the game's UI does
    python tools/p3.py get "dev/destroy?class=AddContentDialog"
    python tools/p3.py get "dev/disconnect"                                       # the controller-disconnected notice
    python tools/p3.py get "dev/inherit"                                          # New Game from clear data (from the title)

For screens whose situation can't be reached (a DLC notice): spawn the screen's actor, build
the pages its reader waits for (the game's own page wrapper and CreateBmdPage, so the mod's page hook sees them), hear
it, destroy it. A bare actor does none of its own logic beyond its spawn; this build's addresses only.

## Batch audit: tools/a11y_audit.py

    python tools/p3.py up --slot 9                     # a dev game in a settled field
    python tools/a11y_audit.py                          # the common menus, about 2 minutes
    python tools/a11y_audit.py --live                   # also the live walk of each
    python tools/a11y_audit.py camp_item config:Sound   # only these (screen[:tab])

For each target it closes whatever is up, opens it, walks it, reads `/widgets`, and closes it again; then it writes
`build/a11y-audit/audit-<time>.md`: a table (items, flagged items, shown-but-not-spoken lines per screen), the
problems, then everything. Text the field itself draws (the prompt behind the camp) is left out of each screen's
list. It never confirms an item, saves or changes a setting. A target that fails to open is listed with the step that
failed.

Two things to read with care in the report: shown-but-not-spoken lines are often fine (a party panel beside a list
the party keys read, a day's "Nothing in particular" the calendar leaves out on purpose), and `unknown ???` may be the
game's own text (a Persona not yet in the compendium).
