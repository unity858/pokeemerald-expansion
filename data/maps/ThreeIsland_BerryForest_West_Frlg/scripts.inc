@ Shaymin (Land Forme) is a hack static on the raised ground (10,10, elevation 5) in the
@ middle of the forest, postgame only (FLAG_SYS_GAME_CLEAR): Shaymin is too strong for the 8-badge Sevii tier.

ThreeIsland_BerryForest_West_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_BerryForest_West_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, ThreeIsland_BerryForest_West_OnResume
	.byte 0

ThreeIsland_BerryForest_West_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

ThreeIsland_BerryForest_West_OnTransition::
	call ThreeIsland_BerryForest_West_EventScript_SetupShaymin
	end

ThreeIsland_BerryForest_West_EventScript_SetupShaymin::
	setupstaticenc STATIC_ENC_SHAYMIN, FLAG_TEMP_HIDE_STATIC_MON, FLAG_SYS_GAME_CLEAR
	return

ThreeIsland_BerryForest_West_EventScript_Shaymin::
	staticencounter STATIC_ENC_SHAYMIN, SPECIES_SHAYMIN
