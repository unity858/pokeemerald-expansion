AlteringCave_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AlteringCave_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, AlteringCave_OnResume
	.byte 0

AlteringCave_OnTransition:
	setflag FLAG_LANDMARK_ALTERING_CAVE
	setupstaticenc STATIC_ENC_HOOPA, FLAG_TEMP_HIDE_STATIC_MON
	end

AlteringCave_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

AlteringCave_EventScript_Hoopa::
	staticencounter STATIC_ENC_HOOPA, SPECIES_HOOPA
