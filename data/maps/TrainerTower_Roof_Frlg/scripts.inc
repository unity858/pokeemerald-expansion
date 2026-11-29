@ Converted for the Emerald build by dev_scripts/kanto/convert_kanto_maps.py.
@ Story events, trainers and items were removed; FRLG flags/vars are not referenced.

TrainerTower_Roof_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TrainerTower_Roof_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, TrainerTower_Roof_OnResume
	.byte 0

TrainerTower_Roof_OnTransition:
	call TrainerTower_Roof_EventScript_SetupLegendaryBeasts
	end

TrainerTower_Roof_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

@ Raikou, Entei and Suicune side by side on the roof, after the 8th badge (default gate).
TrainerTower_Roof_EventScript_SetupLegendaryBeasts::
	setupstaticenc STATIC_ENC_RAIKOU, FLAG_TEMP_HIDE_STATIC_MON
	setupstaticenc STATIC_ENC_ENTEI, FLAG_TEMP_HIDE_STATIC_MON_2
	setupstaticenc STATIC_ENC_SUICUNE, FLAG_TEMP_HIDE_STATIC_MON_3
	return

TrainerTower_Roof_EventScript_Raikou::
	staticencounter STATIC_ENC_RAIKOU, SPECIES_RAIKOU, HackStatic_EventScript_LegendaryBattle

TrainerTower_Roof_EventScript_Entei::
	staticencounter STATIC_ENC_ENTEI, SPECIES_ENTEI, HackStatic_EventScript_LegendaryBattle

TrainerTower_Roof_EventScript_Suicune::
	staticencounter STATIC_ENC_SUICUNE, SPECIES_SUICUNE, HackStatic_EventScript_LegendaryBattle
