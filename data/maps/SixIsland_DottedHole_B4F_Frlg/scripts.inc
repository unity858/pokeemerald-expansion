@ Converted for the Emerald build by dev_scripts/kanto/convert_kanto_maps.py.
@ Story events, trainers and items were removed; FRLG flags/vars are not referenced.
@ Koraidon (4,5) and Miraidon (8,5) are hack statics, postgame only (FLAG_SYS_GAME_CLEAR),
@ both holding Booster Energy. Gouging Fire used to be a static here; it is now wild on
@ Dotted Hole B2F (postgame).

SixIsland_DottedHole_B4F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_DottedHole_B4F_Frlg_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SixIsland_DottedHole_B4F_Frlg_OnResume
	.byte 0

SixIsland_DottedHole_B4F_Frlg_OnTransition:
	call SixIsland_DottedHole_B4F_Frlg_EventScript_SetupKoraidon
	call SixIsland_DottedHole_B4F_Frlg_EventScript_SetupMiraidon
	end

SixIsland_DottedHole_B4F_Frlg_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

@ Postgame only.
SixIsland_DottedHole_B4F_Frlg_EventScript_SetupKoraidon::
	setupstaticenc STATIC_ENC_KORAIDON, FLAG_TEMP_HIDE_STATIC_MON, FLAG_SYS_GAME_CLEAR
	return

@ Postgame only. Moved here from the Power Plant (same ID).
SixIsland_DottedHole_B4F_Frlg_EventScript_SetupMiraidon::
	setupstaticenc STATIC_ENC_MIRAIDON, FLAG_TEMP_HIDE_STATIC_MON_2, FLAG_SYS_GAME_CLEAR
	return

SixIsland_DottedHole_B4F_Frlg_EventScript_Koraidon::
	staticencounter STATIC_ENC_KORAIDON, SPECIES_KORAIDON, HackStatic_EventScript_LegendaryBattle, ITEM_BOOSTER_ENERGY

SixIsland_DottedHole_B4F_Frlg_EventScript_Miraidon::
	staticencounter STATIC_ENC_MIRAIDON, SPECIES_MIRAIDON, HackStatic_EventScript_LegendaryBattle, ITEM_BOOSTER_ENERGY
