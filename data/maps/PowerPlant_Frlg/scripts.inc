@ Converted for the Emerald build by dev_scripts/kanto/convert_kanto_maps.py.
@ Story events, trainers and items were removed; FRLG flags/vars are not referenced.
@ Zekrom (barrel room, northeast) is a hack static, after the League (FLAG_SYS_GAME_CLEAR).
@ Eternatus (in front of the south generator, Miraidon's old spot; Miraidon moved to Dotted
@ Hole B4F) is a hack static after the 8th badge that also needs Zacian and Zamazenta.

PowerPlant_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PowerPlant_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, PowerPlant_OnTransition
	.byte 0

PowerPlant_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

PowerPlant_OnTransition::
	call PowerPlant_EventScript_SetupZekrom
	call PowerPlant_EventScript_SetupEternatus
	end

@ Postgame only.
PowerPlant_EventScript_SetupZekrom::
	setupstaticenc STATIC_ENC_ZEKROM, FLAG_TEMP_HIDE_STATIC_MON, FLAG_SYS_GAME_CLEAR
	return

@ 8th badge (default gate), and only once Zacian and Zamazenta are both caught (Pokédex)
@ and both in the party (CheckEternatusEncounterConditions), checked on map load.
PowerPlant_EventScript_SetupEternatus::
	setupstaticenc STATIC_ENC_ETERNATUS, FLAG_TEMP_HIDE_STATIC_MON_2
	specialvar VAR_RESULT, CheckEternatusEncounterConditions
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	setflag FLAG_TEMP_HIDE_STATIC_MON_2
	return

PowerPlant_EventScript_Zekrom::
	staticencounter STATIC_ENC_ZEKROM, SPECIES_ZEKROM, HackStatic_EventScript_LegendaryBattle

@ No held item.
PowerPlant_EventScript_Eternatus::
	staticencounter STATIC_ENC_ETERNATUS, SPECIES_ETERNATUS
