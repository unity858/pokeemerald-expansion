@ Zarude is a hack static on the raised ground (24,20, elevation 5) in the middle of the
@ pond, after the 8th badge (FLAG_BADGE08_GET).

PetalburgWoods_East_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PetalburgWoods_East_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgWoods_East_OnTransition
	.byte 0

PetalburgWoods_East_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

PetalburgWoods_East_OnTransition::
	call PetalburgWoods_East_EventScript_SetupZarude
	end

PetalburgWoods_East_EventScript_SetupZarude::
	setupstaticenc STATIC_ENC_ZARUDE, FLAG_TEMP_HIDE_STATIC_MON, FLAG_BADGE08_GET
	return

PetalburgWoods_East_EventScript_Zarude::
	staticencounter STATIC_ENC_ZARUDE, SPECIES_ZARUDE
