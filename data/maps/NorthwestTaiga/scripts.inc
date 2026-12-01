NorthwestTaiga_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NorthwestTaiga_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, NorthwestTaiga_OnResume
	.byte 0

NorthwestTaiga_OnTransition:
	setupstaticenc STATIC_ENC_GLASTRIER, FLAG_TEMP_HIDE_STATIC_MON
	end

NorthwestTaiga_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

@ Glastrier: snow clearing in the middle of the taiga. After the 8th badge (default gate).
NorthwestTaiga_EventScript_Glastrier::
	staticencounter STATIC_ENC_GLASTRIER, SPECIES_GLASTRIER
