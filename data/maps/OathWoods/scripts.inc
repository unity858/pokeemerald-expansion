@ Oath Woods, off Route 136 (modelled on B2W2's Pledge Grove).
@ Keldeo (Ordinary Form) is a hack static at (8,7) (STATIC_ENC_KELDEO, data/scripts/hack_statics.inc).
@ It only appears with the 8th badge (FLAG_BADGE08_GET) and with Cobalion, Terrakion and
@ Virizion all in the party (IsSwordsOfJusticeInParty, eggs don't count), checked on map load.

OathWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OathWoods_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, OathWoods_OnResume
	.byte 0

OathWoods_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

OathWoods_OnTransition::
	call OathWoods_EventScript_SetupKeldeo
	end

OathWoods_EventScript_SetupKeldeo::
	setflag FLAG_TEMP_HIDE_STATIC_MON
	specialvar VAR_RESULT, IsSwordsOfJusticeInParty
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setupstaticenc STATIC_ENC_KELDEO, FLAG_TEMP_HIDE_STATIC_MON, FLAG_BADGE08_GET
	return

OathWoods_EventScript_Keldeo::
	staticencounter STATIC_ENC_KELDEO, SPECIES_KELDEO
