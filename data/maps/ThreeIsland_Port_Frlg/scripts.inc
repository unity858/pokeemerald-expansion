@ Converted for the Emerald build by dev_scripts/kanto/convert_kanto_maps.py.
@ Story events, trainers and items were removed; FRLG flags/vars are not referenced.

ThreeIsland_Port_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_Port_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, ThreeIsland_Port_OnResume
	.byte 0

ThreeIsland_Port_OnTransition:
	setupstaticenc STATIC_ENC_TAPU_BULU, FLAG_TEMP_HIDE_STATIC_MON
	end

ThreeIsland_Port_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

ThreeIsland_Port_EventScript_TapuBulu::
	staticencounter STATIC_ENC_TAPU_BULU, SPECIES_TAPU_BULU, HackStatic_EventScript_LegendaryBattle, ITEM_TERRAIN_EXTENDER

ThreeIsland_Port_EventScript_Woman::
	lock
	faceplayer
	goto ThreeIsland_Port_EventScript_WomanLostelleFound

ThreeIsland_Port_EventScript_WomanLostelleFound::
	msgbox ThreeIsland_Port_Text_EverythingTurnedOutForBest
	release
	end

ThreeIsland_Port_Text_EverythingTurnedOutForBest::
	.string "Those BIKERS ran off, and\n"
	.string "LOSTELLE was found safe.\p"
	.string "Everything turned out for the best!$"
