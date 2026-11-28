@ Dialga, Palkia and Giratina (Origin) and Arceus are hack statics, postgame only
@ (FLAG_SYS_GAME_CLEAR); Arceus also needs the trio caught and all type plates.

SpearPillar_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SpearPillar_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SpearPillar_OnTransition
	.byte 0

SpearPillar_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

SpearPillar_OnTransition::
	call SpearPillar_EventScript_SetupLegendaries
	end

SpearPillar_EventScript_SetupLegendaries::
	setupstaticenc STATIC_ENC_DIALGA, FLAG_TEMP_HIDE_STATIC_MON, FLAG_SYS_GAME_CLEAR
	setupstaticenc STATIC_ENC_PALKIA, FLAG_TEMP_HIDE_STATIC_MON_2, FLAG_SYS_GAME_CLEAR
	setupstaticenc STATIC_ENC_GIRATINA, FLAG_TEMP_HIDE_STATIC_MON_3, FLAG_SYS_GAME_CLEAR
	setupstaticenc STATIC_ENC_ARCEUS, FLAG_TEMP_HIDE_STATIC_MON_4, FLAG_SYS_GAME_CLEAR
	specialvar VAR_RESULT, CheckArceusEncounterConditions
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	setflag FLAG_TEMP_HIDE_STATIC_MON_4
	return

SpearPillar_EventScript_Dialga::
	staticencounter STATIC_ENC_DIALGA, SPECIES_DIALGA_ORIGIN, HackStatic_EventScript_LegendaryBattle, ITEM_ADAMANT_CRYSTAL

SpearPillar_EventScript_Palkia::
	staticencounter STATIC_ENC_PALKIA, SPECIES_PALKIA_ORIGIN, HackStatic_EventScript_LegendaryBattle, ITEM_LUSTROUS_GLOBE

SpearPillar_EventScript_Giratina::
	staticencounter STATIC_ENC_GIRATINA, SPECIES_GIRATINA_ORIGIN, HackStatic_EventScript_LegendaryBattle, ITEM_GRISEOUS_CORE

@ Arceus: only once Dialga, Palkia and Giratina are caught (Pokédex) and every type
@ plate is in the bag (CheckArceusEncounterConditions). No held item.
SpearPillar_EventScript_Arceus::
	staticencounter STATIC_ENC_ARCEUS, SPECIES_ARCEUS

@ Portal ported from R.O.W.E. (NewMauville_EventScript_WarptoPowerPlant): talk to it,
@ Hoopa cries, then a normal warp (SE_EXIT + fade) to the paired portal.
SpearPillar_EventScript_PortalToIndigoPlateau::
	lock
	waitse
	playmoncry SPECIES_HOOPA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	warp MAP_INDIGO_PLATEAU_EXTERIOR, 13, 8
	waitstate
	release
	end
