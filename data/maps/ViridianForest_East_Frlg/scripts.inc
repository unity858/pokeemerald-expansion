ViridianForest_East_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianForest_East_Frlg_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, ViridianForest_East_Frlg_OnResume
	.byte 0

@ No gate (0): Kanto is only reachable after the Hoenn League anyway.
ViridianForest_East_Frlg_OnTransition:
	setupstaticenc STATIC_ENC_ZACIAN, FLAG_TEMP_HIDE_STATIC_MON, 0
	setupstaticenc STATIC_ENC_ZAMAZENTA, FLAG_TEMP_HIDE_STATIC_MON_2, 0
	end

ViridianForest_East_Frlg_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

@ Zacian (Hero of Many Battles) holding the Rusted Sword: becomes Crowned Sword at the
@ start of the battle (FORM_CHANGE_BEGIN_BATTLE) and reverts to Hero when caught.
ViridianForest_East_Frlg_EventScript_Zacian::
	staticencounter STATIC_ENC_ZACIAN, SPECIES_ZACIAN, HackStatic_EventScript_LegendaryBattle, ITEM_RUSTED_SWORD

@ Zamazenta (Hero of Many Battles) holding the Rusted Shield: becomes Crowned Shield at
@ the start of the battle and reverts to Hero when caught.
ViridianForest_East_Frlg_EventScript_Zamazenta::
	staticencounter STATIC_ENC_ZAMAZENTA, SPECIES_ZAMAZENTA, HackStatic_EventScript_LegendaryBattle, ITEM_RUSTED_SHIELD
