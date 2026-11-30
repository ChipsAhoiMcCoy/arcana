# Accessibility coverage

Every menu, submenu, popup, dialog and event screen of the base game (Episode Aigis left out), the game class behind
it, the mod code that reads it, and how complete that reading is. This goes below the screen level of
menu-coverage.md: each option type inside a screen was checked too (lists, sliders, toggles, choice lists, key
bindings, "press a key" prompts, confirm questions, sort and filter states, numbers shown only on screen).

Audit of 2026-11-30: the game's UI classes and Blueprints against `src/`, then each screen opened and walked in a dev
game with the dev server's `/open` and `/walk` (docs/debug-http.md) where a save could reach it.

**Status:** **full** = everything the screen shows or asks is spoken; **partial** = it works, but something shown is
not said (the notes say what); **missing** = not read at all; **unused** = the class exists but the base game never
shows it (the evidence is in the notes). **Checked:** *live* = walked in the dev game on 2026-11-30; *code* = read
from the game's code and the mod's, not seen running.

## Title and saves

| Screen | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Boot notices, logos, press any button | TitleState* (Caution, Logo, PressWait), ARightsNotation | screens/title.cpp | full | live | |
| Online features question | TitleStateNetworkCheck, system message | msg.cpp, screens/choice.cpp | full | live | |
| Title menu | ATitleActor | screens/title.cpp (title_menu) | full | live | Labels are the mod's own words |
| Difficulty | ADifficultySelectionActor | screens/title.cpp (difficulty) | full | code | First sentence on each move, the rest in the detail buffer |
| Title credits (Z) | ATitleCredit | screens/credits.cpp | full | code | |
| Quit game question | FMessageDialog (a Windows message box) | none needed | full | code | A native Windows box: the screen reader reads it itself. Not seen live |
| Save, Load, Rewind lists | AUISaveLoad, AUISaveDialog, AUILoadDialog, AUIRestore | screens/save_load.cpp | full | live | Fixed 2026-11-30: slots numbered by the game's own SlotNo; slot 0 is "Network save" (only there with Network Functions on: not seen live) |
| Overwrite, rewind and load questions | system messages | msg.cpp, screens/choice.cpp | full | live | The question with its two buttons ("Space for yes, C for no") |
| New game from clear data | AUIDataInheritanceActor | save_load.cpp, msg.cpp, title.cpp | full | code | Not seen live |
| Clear-data save after the ending | AUIClearSaveActor | save_load.cpp (a subclass of the save list), msg.cpp | full | code | Not seen live |
| DLC notices (new DLC detected, DLC needed, install in progress) | AAddContentDialog, BMD_AddContent_Message | screens/addcontent.cpp, msg.cpp | full | live (staged) | Added 2026-11-30: while the dialog is up and no message window has its text, the pages built from its file are read, each new page as it comes. Heard with the dialog spawned and its pages built by the game's own page builder (/dev/spawn, /dev/bmdpage): "The following DLC has been detected:", then "DLC costumes can be obtained...", and "The selected save data cannot be loaded without DLC access...". The DLC names the real dialog fills in were not staged |

## Camp menu

| Screen | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Camp root | UCmpRoot | screens/camp.cpp | full | live | Locked entries say "unavailable"; help line in the detail buffer |
| Item (list, categories, member, Persona) | UCmpItem | screens/camp_item.cpp | full | live | Category names are the mod's English words (translation only) |
| Skill (member, skill, target) | UCmpSkill | screens/camp_skill.cpp | full | live | |
| Equip (member, slot, gear, compare) | UCmpEquip | screens/camp_equip.cpp | full | live | The member list does not read the gear drawn beside it; the slot list that follows does |
| Persona list and status page | UCmpPersona, APersonaStatus | screens/camp_persona.cpp, persona_status.cpp | full | live | Release (H) asks through a system question |
| Persona lore page | PersonaStatusCommentarySeq, BMD_PersonaHelp | screens/persona_status.cpp | full | live | Fixed 2026-11-30: every status page ends with a Description section, the game's lore paragraph for that Persona. The game's own lore page opens on input (6, 0x20), a key not found on the keyboard; the section makes the key unnecessary |
| Incense stat-up page | PersonaStatusParamUpSeq (made by Item's update) | screens/camp_item.cpp | full | live | Fixed 2026-11-30: "Nekomata: Strength 7, up 1" (it was silent) |
| Stats list, Tactics, orders | UCmpStatus | screens/camp_stats.cpp | full | live | |
| Stats member page | CmpCharacterStatus | screens/camp_stats.cpp (camp_stats_page) | full | code | |
| Social Link list and page | UCmpCommu, CmpCommuDetails | screens/camp_social.cpp | full | live | |
| Quest: Elizabeth's requests | UIRequest (camp tab and her counter) | screens/quest.cpp | full | live | Fixed 2026-11-30: each request's number; a request not offered yet says "Not yet available" (was "question mark"); the camp's tabs say their name. Fixed too: the sort (X / RT, UIRequest +0x314) says "Sorted by status" or "Default order" |
| Quest: Missing Persons | UIMissingPerson (camp tab and police board) | screens/quest.cpp | full | live | The board opened empty on the April save |
| Calendar | UCmpCalendar | screens/camp_calendar.cpp | full | live | Days with nothing planned are quiet on purpose |
| System | UCmpSystem | screens/camp_system.cpp | full | live | |
| Tutorials list | AUITutorial | screens/tutorial_list.cpp | full | live | |
| Dictionary | AUIDictionary | screens/dictionary.cpp | full | live | A term opens as a message window |
| Log | AUIBackLog | screens/backlog.cpp | full | code | |

## Config

| Screen / element | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Tab list (5 tabs) | AUIConfiguration (state 5) | screens/config.cpp | full | live | Each tab with its description |
| Game System tab: on/off rows, Camera / Mouse / Gamepad speed, Voice Language, Difficulty, Button Display, BGM rows | FDrawConfigParam (DCPT_FLAG, VALUE, LANGUAGE, SELECT, BGM) | config.cpp | full | live | All 24 rows walked. Difficulty reads its name ("Peaceful"), not a number |
| BGM playlists | UConfig[Dungeon]BGMSelectDialog (states 11 to 13) | config.cpp | full | code | |
| Sound tab: volume sliders | DCPT_VALUE | config.cpp | full | live | "100"; the default mark on the bar is not said (a choice, not a gap) |
| Sound Output | ListType 2 | config.cpp | full | live | Fixed 2026-11-30: the whole device name; it read the game's cut label "Headphones (..." |
| Graphics tab: preset, scale, shadows, brightness, frame rate, reflections | choice lists, slider | config.cpp | full | live | Fixed 2026-11-30: rows a preset changes read their new value at once (Shadow Quality said "High" under "Middle") |
| Display tab: resolution, screen mode, monitor, VSync | choice lists | config.cpp | full | live | Monitor reads "1", as the game shows it |
| Key configuration pages (Keyboard, Mouse, Gamepad by category) | KEY_CONFIG rows (ListType 10) | config.cpp, core/key_name | full | live | Fixed before this audit (every key named) |
| "Enter a key to bind to ..." capture prompt | system message | msg.cpp | full | live | Read in full; Escape cancels and the row is read again |
| Key already assigned / apply / keys not set / reset questions | system messages | msg.cpp, choice.cpp | full | code | Not triggered live (it would change your key bindings) |
| "Save changes?" on leaving | system message | msg.cpp, choice.cpp | full | code | Not seen live: the test put every value back first |
| Display change "keep these settings?" countdown | system message | msg.cpp | full | code | |
| Restore defaults | game key on a tab | config.cpp | full | code | No message of its own; changed rows now read their new values (one row refreshed a frame) |

## Town, shops and the Velvet Room

| Screen | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Mail list and reading | AMailActor | screens/mail.cpp | full | live | Fixed 2026-11-30: "unread" on a text not opened yet (only "new" was said) |
| New mail icon, unread count | AUIMailIconDraw | stats.cpp | full | code | |
| Town map, "Where should I go?" | AUITownMapActor, UUILocationSelect | screens/town_map.cpp | full | live | |
| Tartarus terminal | AUIDungeonTransfer | screens/terminal.cpp | full | code | Unsure whether its "You are here" row is the current floor or the highest reached (see overnight-report.md) |
| Fuuka's support menu and party panel | AUIMiscSupportPartyPanel | party.cpp, msg.cpp | full | code | |
| Item shop, weapon shop | AFclItemShop, AFclWeaponShop (AFclShopBase) | screens/shop.cpp | full | live | Fixed 2026-11-30: the buy and sell questions name the item, count and total. Selling not tried live |
| Antique shop (fusion, trades) | AFclAntiqueShop | screens/shop.cpp | full | code | Closed at night on the dev save |
| Simple shops, TV mail order, money panel | AFclSimpleShop, FLD_MAIL_ORDER_*, AUIMiscMoney | shop.cpp, choice.cpp, stats.cpp | full | code | |
| Generic SELECT lists (fortune, garden, Igor's talk, game over) | AUIGenericSelect | screens/generic_select.cpp | full | code | |
| Velvet Room: top, fusion methods, results, inheritance | AUIVelvetRoom, UICombine | screens/velvet.cpp | full | live (top menu) | |
| Compendium, registration | UICompleteBook(Regist) | screens/velvet.cpp | full | live | Fixed 2026-11-30: the Tab filter (UICompleteBook +0x128) says "Registered only" / "All Personas" |
| Elizabeth's request counter | AUIVelvetRoomRequest | screens/quest.cpp | full | live | |
| Missing Persons board | AUIMissingPersonActor | screens/quest.cpp | full | live | |

## Conversations, notices and events

| Screen | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Dialogue, narration, thoughts | UMsgManager windows | msg.cpp | full | live | |
| Dialogue choices | USelItem | screens/choice.cpp | full | live | |
| System yes / no questions | system message window | msg.cpp | full | live | Answered with buttons (Space yes, C no), not a list: there is no answer selected first to say. Recognised by the question's wording; every system question seen was phrased as one (the window has no reflected yes / no flag) |
| Tutorial pop-ups | MsgProcWindow_Tutorial | msg.cpp, core/tutorial_text | full | live | Text and pages read. Fixed 2026-11-30: the picture (T_UI_Tutorial_*, 87 in the PC build) is described after the first page that shows it |
| Name entry (the contract) | ANameEntry | screens/name_entry.cpp | full | code | |
| Item get, money get | AUIMiscGetItemDraw, money | screens/get_item.cpp, stats.cpp | full | code | |
| Stats up | AUIGetHeroParameterDraw | screens/stats_up.cpp | full | code | |
| Social Link rank up, points | AUICmmRankUpDraw, AUIGetCommunityPointDraw | screens/rank_up.cpp, social.cpp | full | code | |
| Day and time change | AUIDayChange, AUITimeChange | calendar.cpp | full | code | |
| Pictures | AUIMiscPictureDraw | picture.cpp | full | code | |
| Story still images | AAtlEvtOnePicture (EVT_SHOW_TEXTURE) | ad.cpp (scene descriptions) | full | code | Five base-game events show one; each event's scene description already describes its still |
| Cut-ins | CutInDraw | cutin.cpp | full | code | |
| Achievements | trophy manager | achievements.cpp | full | code | |
| Controller disconnected | UUmgDialog (WBP_UmgDialog4) | screens/umg_dialog.cpp | full | code | |
| Field interaction prompt | AUIMiscCheckDraw | field_hud.cpp | full | live | Fixed 2026-11-30: no longer said between two camp menus |
| Objectives panel | AUIActionSuggestionDraw | field_hud.cpp | full | code | |
| Event skip prompt | WBP_EventSkipWidget | event_skip.cpp | full | code | |
| Movies, credits | BP_MoviePlayer_C, AStaffRoll | screens/movie.cpp, credits.cpp | full | code | |
| Online answers and actions | AUIVoiceAction, AUIVoiceAnswer | screens/net_voice.cpp | full | code | |
| Online fetch indicator | AUIVoiceConnect (UI type 0x28), AUIVoiceConnectWatching | screens/net_voice.cpp (net_connect) | full | live (staged) | Added 2026-11-30: "Connecting online" once as it appears. Spawned by the day's scheduler only with Network Functions on; draws no text. Heard with the indicator's actor spawned in the dev game (/dev/spawn: no scheduler, nothing sent online) |

## Battle

| Element | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Command wheel, turn, target | BP_BtlTopUI_C, BP_BtlGuiComponent_C | screens/battle.cpp | full | live | |
| Skills, items, targets, Theurgy, Shift | BP_BtlSkillList_C and the other lists | screens/battle_menus.cpp | full | code | |
| Tactics | BP_BtlStrategyInstruct_C | battle_menus.cpp | full | live | Fixed 2026-11-30: "Escape, already requested" |
| Survey, Analyze | BP_BtlTacticsCheck_C, BP_BtlGuiAnalyze_C | battle_menus.cpp | full | code | |
| Assist (F / RB) | BP_BtlGuiNavigation_C (state 13) | battle.cpp, battle_menus.cpp | full | code | Fixed 2026-11-30: "Skills, Assist suggests" on the list it opens, "Assist suggests attacking ...". Assist did nothing in the dev game's bare battles (April, June, August saves): not heard live |
| All-Out Attack and Guard prompts | BtlGuiStateManager states 5 and 11 | battle.cpp | full | code | |
| Hits, damage, ailments, knock-outs | BP_BtlGuiDamage2_C, HP watch | battle.cpp | full | live | |
| Total damage panel | BP_BtlGuiDamage2_C type 10 (CreateAllAddDamage) | battle.cpp | full | live | Fixed 2026-11-30: "1234 damage in all" (triggered directly; see the test list for an All-Out Attack) |
| Enemies joining mid-battle | the core's EnemyList | battle.cpp | full | code | Fixed 2026-11-30: "Joining the battle: ..." (no summon staged live) |
| Situation banners, countdown, advantage | BP_BtlGuiJyokyoHelp_C, BP_BtlCountdown_C, BP_BtlGuiEncountAlert | battle.cpp | full | code | |
| Navigator and party lines | MsgAssist windows | msg.cpp | full | code | Logged, not spoken, by the player's choice |
| Shuffle Time | BtlShuffleMainBase | screens/shuffle.cpp | full | code | |
| Victory: EXP, money, items, level ups | BtlResultUIBase | screens/battle_result.cpp | full | code | An ally's level up draws only its icon, "LEVEL UP" and the level (LvupAlly* sprites), as the mod says it. Result states 5 and 6 never occurred in 99 logged result transitions (4 and 3 go straight to 7) |
| Persona status in battle | APersonaStatus | persona_status.cpp (battle_persona) | full | code | |
| Game over poem and choices | AUIGameOverPoem, SEL_GENERIC_EX | rank_up.cpp, generic_select.cpp | full | live | |

## Not used in the base game

AUIHeroParameterStatus (its script commands do nothing), AUIDialogBase / Single / Double (never created), UErrorDialog,
UMessageDialog, USignedInDialog, UIDrawGamerTag (console only), AUIProgressBarDraw (chunk install, not on Steam),
ALocalizeStaffRoll (no caller). Watch `/watch/born?match=` for any of them if a silent screen is reported.
