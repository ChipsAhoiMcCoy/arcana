# Accessibility coverage

Every menu, submenu, popup, dialog and event screen of the base game (Episode Aigis left out), the game class behind
it, the mod code that reads it, and how complete that reading is. This goes below the screen level of
menu-coverage.md: each option type inside a screen was checked too (lists, sliders, toggles, choice lists, key
bindings, "press a key" prompts, confirm questions, sort and filter states, numbers shown only on screen).

Audit of 2026-11-30: the game's UI classes and Blueprints against `src/`, then each screen opened and walked in a dev
game with the dev server's `/open` and `/walk` (docs/debug-http.md) where a save could reach it.

**Status:** **full** = everything the screen shows or asks is spoken; **partial** = it works, but something shown is
not said (the notes say what); **missing** = not read at all; **unused** = the class exists but the base game never
shows it (the evidence is in the notes). **Checked:** *live (2026-11-30)* = heard in the dev game tonight; *live (staged)* = heard with the screen's objects
staged by the dev tools; *live (2026-11-28 table)* = verified live in the project's earlier menu-coverage.md and not
changed since; *live (2026-11-25 sweep)* = heard in the earlier overnight sweep; *code* = read from the game's code and the mod's only. Plain *live* is tonight's too.

## Title and saves

| Screen | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Boot notices, logos, press any button | TitleState* (Caution, Logo, PressWait), ARightsNotation | screens/title.cpp | full | live | |
| Online features question | TitleStateNetworkCheck, system message | msg.cpp, screens/choice.cpp | full | live | |
| Title menu | ATitleActor | screens/title.cpp (title_menu) | full | live | Labels are the mod's own words |
| Difficulty | ADifficultySelectionActor | screens/title.cpp (difficulty) | full | live (2026-11-28 table) | First sentence on each move, the rest in the detail buffer |
| Title credits (Z) | ATitleCredit | screens/credits.cpp | full | live (2026-11-30) | "Credits. Tab twice skips them." heard from the title menu |
| Quit game question | FMessageDialog (a Windows message box) | none needed | full | live (2026-11-30) | A native Windows box: the screen reader reads it itself. Not seen live. Window closed on a dev game: a standard Windows dialog (#32770) titled "Persona 3 Reload", text "Any progress made since your last save will be lost. Are you sure you wish to exit the game?", buttons Yes / No, which screen readers read natively; answered No |
| Save, Load, Rewind lists | AUISaveLoad, AUISaveDialog, AUILoadDialog, AUIRestore | screens/save_load.cpp | full | live | Fixed 2026-11-30: slots numbered by the game's own SlotNo; slot 0 is "Network save" (only there with Network Functions on: not seen live) |
| Overwrite, rewind and load questions | system messages | msg.cpp, screens/choice.cpp | full | live | The question with its two buttons ("Space for yes, C for no") |
| New game from clear data | AUIDataInheritanceActor, BMD_DataInheritance | save_load.cpp, msg.cpp, screens/addcontent.cpp (data_inheritance) | full | live (staged) | Opened through the game's own setup (/dev/inherit, FUN_1413b75e0(0)) from the title menu: both notices and the save list read. Fixed 2026-11-30: the list of what carries over (the notice's later pages, all on screen at once) was not said; it is now, then "Always carried over: ..." for the items drawn in red |
| Clear-data save after the ending | AUIClearSaveActor | save_load.cpp (a subclass of the save list), msg.cpp | full | live (staged) | Not seen live. CALL_CLEAR_SAVE run from a field: its notices read ("If you load the data you save here, you will start the game over..."; "If you overwrite the original save..."); nothing saved |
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
| Stats member page | CmpCharacterStatus | screens/camp_stats.cpp (camp_stats_page) | full | live (2026-11-30) | "Stats. Makoto, level 3, HP 83 of 83, ..." heard |
| Social Link list and page | UCmpCommu, CmpCommuDetails | screens/camp_social.cpp | full | live | |
| Quest: Elizabeth's requests | UIRequest (camp tab and her counter) | screens/quest.cpp | full | live | Fixed 2026-11-30: each request's number; a request not offered yet says "Not yet available" (was "question mark"); the camp's tabs say their name. Fixed too: the sort (X / RT, UIRequest +0x314) says "Sorted by status" or "Default order" |
| Quest: Missing Persons | UIMissingPerson (camp tab and police board) | screens/quest.cpp | full | live | The board opened empty on the April save. Fixed 2026-11-30: each case says its deadline (the Deadline column) |
| Calendar | UCmpCalendar | screens/camp_calendar.cpp | full | live | Days with nothing planned are quiet on purpose |
| System | UCmpSystem | screens/camp_system.cpp | full | live | |
| Tutorials list | AUITutorial | screens/tutorial_list.cpp | full | live | |
| Dictionary | AUIDictionary | screens/dictionary.cpp | full | live | A term opens as a message window |
| Log | AUIBackLog | screens/backlog.cpp | full | live (2026-11-30) | Heard; an empty log reads "None", the game's own word |

## Config

| Screen / element | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Tab list (5 tabs) | AUIConfiguration (state 5) | screens/config.cpp | full | live | Each tab with its description |
| Game System tab: on/off rows, Camera / Mouse / Gamepad speed, Voice Language, Difficulty, Button Display, BGM rows | FDrawConfigParam (DCPT_FLAG, VALUE, LANGUAGE, SELECT, BGM) | config.cpp | full | live | All 24 rows walked. Difficulty reads its name ("Peaceful"), not a number |
| BGM playlists | UConfig[Dungeon]BGMSelectDialog (states 11 to 13) | config.cpp | full | live (2026-11-28 table) | |
| Sound tab: volume sliders | DCPT_VALUE | config.cpp | full | live | "100"; the default mark on the bar is not said (a choice, not a gap) |
| Sound Output | ListType 2 | config.cpp | full | live | Fixed 2026-11-30: the whole device name; it read the game's cut label "Headphones (..." |
| Graphics tab: preset, scale, shadows, brightness, frame rate, reflections | choice lists, slider | config.cpp | full | live | Fixed 2026-11-30: rows a preset changes read their new value at once (Shadow Quality said "High" under "Middle") |
| Display tab: resolution, screen mode, monitor, VSync | choice lists | config.cpp | full | live | Monitor reads "1", as the game shows it |
| Key configuration pages (Keyboard, Mouse, Gamepad by category) | KEY_CONFIG rows (ListType 10) | config.cpp, core/key_name | full | live | Fixed before this audit (every key named) |
| "Enter a key to bind to ..." capture prompt | system message | msg.cpp | full | live | Read in full; Escape cancels and the row is read again |
| Key already assigned / apply / keys not set / reset questions | system messages | msg.cpp, choice.cpp | full | live (2026-11-30) | Not triggered live (it would change your key bindings). "There is a conflict with the following key binding: Character Movement (Forward) Overwrite the existing key binding? Space for yes, C for no." heard; answered No, nothing changed |
| "Save changes?" on leaving | system message | msg.cpp, choice.cpp | full | live (2026-11-30) | Not seen live: the test put every value back first. The game asks "Exit without applying changes?": heard with its buttons; nothing applied |
| Display change "keep these settings?" countdown | system message | msg.cpp | full | live (2026-11-30) | "Display settings have been adjusted. Do you wish to keep these changes? (Settings will revert in 10 seconds.) Space for yes, C for no." heard after Screen Mode was set to Window; answered No, reverted |
| Restore defaults | game key on a tab | config.cpp | full | live (2026-11-30) | No message of its own; changed rows now read their new values (one row refreshed a frame). A preset change, then leaving without applying: the rows followed and the change was discarded |

## Town, shops and the Velvet Room

| Screen | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Mail list and reading | AMailActor | screens/mail.cpp | full | live | Fixed 2026-11-30: "unread" on a text not opened yet (only "new" was said) |
| New mail icon, unread count | AUIMailIconDraw | stats.cpp | full | live (2026-11-30) | "New mail" heard as a text arrived |
| Town map, "Where should I go?" | AUITownMapActor, UUILocationSelect | screens/town_map.cpp | full | live | |
| Tartarus terminal | AUIDungeonTransfer | screens/terminal.cpp | full | live (2026-11-28 table) | The game's marked row is the furthest floor reached, and the mod says so ("furthest floor reached") |
| Fuuka's support menu and party panel | AUIMiscSupportPartyPanel | party.cpp, msg.cpp | full | live (2026-11-30 fix) | Reworked on 2026-11-29 and again on 2026-11-30: the party is read from the panel's own state alone (its script's open and close commands are one handler), so no later choice starts with the party's HP and SP. Every path checked live: the list, Hold on, a skill used or cancelled, her confirm choice |
| Item shop, weapon shop | AFclItemShop, AFclWeaponShop (AFclShopBase) | screens/shop.cpp | full | live | Fixed 2026-11-30: the buy and sell questions name the item, count and total. Selling not tried live |
| Antique shop (fusion, trades) | AFclAntiqueShop | screens/shop.cpp | full | live (2026-11-28 table) | Closed at night on the dev save |
| Simple shops, TV mail order, money panel | AFclSimpleShop, FLD_MAIL_ORDER_*, AUIMiscMoney | shop.cpp, choice.cpp, stats.cpp | full | live (staged) | The money panel is read with the purchase question it accompanies (price and wallet first); shown alone (CALL_MONEY_PANEL, staged) it holds only the wallet, which the status key reads |
| Generic SELECT lists (fortune, garden, Igor's talk, game over) | AUIGenericSelect | screens/generic_select.cpp | full | live (2026-11-28 table) | |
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
| Name entry (the contract) | ANameEntry | screens/name_entry.cpp | full | live (2026-11-30) | "First name, blank, 1 of 3" heard (/open?screen=name_entry) |
| Item get, money get | AUIMiscGetItemDraw, money | screens/get_item.cpp, stats.cpp | full | live (2026-11-30) | "Got Power Incense I", "Got 100 yen" heard |
| Stats up | AUIGetHeroParameterDraw | screens/stats_up.cpp | full | live (2026-11-30) | "Academics up to rank 2, Average" heard (ADD_HERO_PARAM_EXP) |
| Social Link rank up, points | AUICmmRankUpDraw, AUIPoetryDraw, AUIGetCommunityPointDraw | screens/rank_up.cpp, social.cpp | full | live (2026-12-31) | New and MAX poems have two and four reviewable passages in the game's text language. Checked English and Russian speech logs, voice starts, confirm and rank cards. Reversal and recovery cards checked 2026-11-24. |
| Theurgy list, Theurgy obtained, Personality card | UITheurgia | screens/theurgy.cpp | full | live (2026-11-28 table) | Since 2026-12-01 a Theurgy or Combat Characteristic obtained gives the Next cue once it takes OK |
| Day and time change | AUIDayChange, AUITimeChange | calendar.cpp | full | live (2026-11-30) | "Wednesday Morning, April 22nd", "Waning crescent moon" heard |
| Pictures | AUIMiscPictureDraw | picture.cpp | full | live (2026-11-30) | Picture 0's description heard (/open?screen=picture) |
| Story still images | AAtlEvtOnePicture (EVT_SHOW_TEXTURE) | ad.cpp (scene descriptions) | full | live (2026-11-30) | Five base-game events show one; each event's scene description already describes its still. Event Cmmu 004_020 replayed: its still's description ("Akihiko remembers a moment in the dorm lounge...") played on cue at 4.0 s |
| Cut-ins | CutInDraw | cutin.cpp | full | live (2026-11-30) | The dev server's /cutin/test plays every cut-in through CUTIN_START and checks each is read (run it in a field). /cutin/test: all 41 cut-ins read |
| Achievements | trophy manager | achievements.cpp | full | live (2026-11-25 sweep) | Heard in the 2026-11-25 overnight sweep; not triggered tonight (they unlock on the real Steam account) |
| Controller disconnected | UUmgDialog (WBP_UmgDialog4) | screens/umg_dialog.cpp | full | live (staged) | "A device was disconnected. Please check the status of the connection. Pressing any button will return you to the game." heard (/dev/disconnect calls the game's own path); a key closed it |
| Field interaction prompt | AUIMiscCheckDraw | field_hud.cpp | full | live | Fixed 2026-11-30: no longer said between two camp menus |
| Objectives panel | AUIActionSuggestionDraw | field_hud.cpp | full | live (2026-11-30) | "New objective: Defeat the large Shadow" heard on the August save |
| Event skip prompt | WBP_EventSkipWidget | event_skip.cpp | full | live (2026-11-26 fix) | Story scenes and their skip checked with the 2026-11-26 change |
| Movies, credits | BP_MoviePlayer_C, AStaffRoll | screens/movie.cpp, credits.cpp | full | live (2026-11-30) | The title credits heard tonight; movies per the earlier audio-description work |
| Online answers and actions | AUIVoiceAction, AUIVoiceAnswer | screens/net_voice.cpp | full | live (offline) |. With Network Functions off (flag 0x40000068 = 0, the default) the N key shows nothing, checked live 2026-11-30. With it on, the screens need data downloaded from Atlus's servers: not run, as it sends the game's data online from the player's account without their say |
| Online fetch indicator | AUIVoiceConnect (UI type 0x28), AUIVoiceConnectWatching | none | n/a | code | An icon with no text, spawned at every change of time with Network Functions on. Left unread on purpose (2026-11-30): the player can do nothing with it, and saying it at each change was noise |

## Battle

| Element | Game class | Mod handler | Status | Checked | Notes |
|---|---|---|---|---|---|
| Command wheel, turn, target | BP_BtlTopUI_C, BP_BtlGuiComponent_C | screens/battle.cpp | full | live | |
| Skills, items, targets, Theurgy, Shift | BP_BtlSkillList_C and the other lists | screens/battle_menus.cpp | full | live (2026-11-30) | The skill list heard in battle ("Skills", "Sati, Agilao, 6 SP, 1 of 7, ..."); the rest per the 2026-11-28 table |
| Tactics | BP_BtlStrategyInstruct_C | battle_menus.cpp | full | live | Fixed 2026-11-30: "Escape, already requested" |
| Survey, Analyze | BP_BtlTacticsCheck_C, BP_BtlGuiAnalyze_C | battle_menus.cpp | full | live (2026-11-28 table) | |
| Assist (F / RB) | BP_BtlGuiNavigation_C (state 13) | battle.cpp, battle_menus.cpp | full | live (2026-11-30) | Fixed 2026-11-30: "Skills, Assist suggests" on the list it opens, "Assist suggests attacking ...". Assist did nothing in the dev game's bare battles (April, June, August saves): not heard live. The game's own Assist state (13) entered through BtlGuiStateManager.SetState: "Assist suggests attacking Liberating Idol"; the skill-list path (13 then 2, as the Blueprint does): "Skills, Assist suggests", then the skill. With the real F key in a late-game battle where the navigator supports: "Assist suggests attacking Servant Tower" |
| All-Out Attack and Guard prompts | BtlGuiStateManager states 5 and 11 | battle.cpp | full | live (2026-11-28 table) | |
| Hits, damage, ailments, knock-outs | BP_BtlGuiDamage2_C, HP watch | battle.cpp | full | live | |
| Total damage panel | BP_BtlGuiDamage2_C type 10 (CreateAllAddDamage) | battle.cpp | full | live | Fixed 2026-11-30: "1234 damage in all" (triggered directly; see the test list for an All-Out Attack) |
| Enemies joining mid-battle | the core's EnemyList | battle.cpp | full | live (2026-11-30) | Fixed 2026-11-30: "Joining the battle: ..." (no summon staged live). Encounter 808 (Servant Tower, Enslaved Cupids): "Servant Tower: Summon", then "Joining the battle: Enslaved Cupid" |
| Situation banners, countdown, advantage | BP_BtlGuiJyokyoHelp_C, BP_BtlCountdown_C, BP_BtlGuiEncountAlert | battle.cpp | full | live (2026-11-30) | The enemy's action banner ("Liberating Idol: Evil Touch") heard |
| Navigator and party lines | MsgAssist windows | msg.cpp | full | live (2026-11-30) | Logged, not spoken, by the player's choice. Fuuka's "Three targets! They're weak, but don't be careless!" went to the log (/msg/history), not to speech, as chosen. A line whose voice is too short to say it is read (2026-12-02); the mod setting Read voiced exploring lines reads the field's ones aloud, never battle's |
| Shuffle Time | BtlShuffleMainBase | screens/shuffle.cpp | full | live (2026-11-28 table) | |
| Victory: EXP, money, items, level ups | BtlResultUIBase | screens/battle_result.cpp | full | live (2026-11-25 sweep) | An ally's level up draws only its icon, "LEVEL UP" and the level (LvupAlly* sprites), as the mod says it. Result states 5 and 6 never occurred in 99 logged result transitions (4 and 3 go straight to 7). Heard in earlier sweeps (escapes, level ups, the per-page reading committed earlier on 2026-11-30) |
| Persona status in battle | APersonaStatus | persona_status.cpp (battle_persona) | full | live (2026-11-28 table) | |
| Game over poem and choices | AUIGameOverPoem, SEL_GENERIC_EX | rank_up.cpp, generic_select.cpp | full | live | |

## Not used in the base game

AUIHeroParameterStatus (its script commands do nothing), AUIDialogBase / Single / Double (never created), UErrorDialog,
UMessageDialog, USignedInDialog, UIDrawGamerTag (console only), AUIProgressBarDraw (chunk install, not on Steam),
ALocalizeStaffRoll (no caller). Watch `/watch/born?match=` for any of them if a silent screen is reported.
