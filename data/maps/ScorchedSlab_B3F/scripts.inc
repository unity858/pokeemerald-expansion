@ Heatran is a hack static in the center of the room, holding its Heatranite,
@ after the 8th badge (FLAG_BADGE08_GET).

ScorchedSlab_B3F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, ScorchedSlab_B3F_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, ScorchedSlab_B3F_OnTransition
	.byte 0

ScorchedSlab_B3F_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

ScorchedSlab_B3F_OnTransition::
	call ScorchedSlab_B3F_EventScript_SetupHeatran
	end

ScorchedSlab_B3F_EventScript_SetupHeatran::
	setupstaticenc STATIC_ENC_HEATRAN, FLAG_TEMP_HIDE_STATIC_MON, FLAG_BADGE08_GET
	return

ScorchedSlab_B3F_EventScript_Heatran::
	staticencounter STATIC_ENC_HEATRAN, SPECIES_HEATRAN, HackStatic_EventScript_LegendaryBattle, ITEM_HEATRANITE
