@ Former Swagger tutor. Swagger is banned in this hack, so he no longer teaches it.
SlateportCity_PokemonFanClub_EventScript_SwaggerTutor::
	msgbox MoveTutor_Text_SwaggerTeach, MSGBOX_NPC
	end

@ Former overworld move tutors. Their moves are taught by the Move Nurse in every
@ POKéMON CENTER now (extraTutors in src/data/pokemon/special_movesets.json), so each
@ NPC only points there. Substitute is TM-only (noTutorMoves), so that NPC points
@ to the TM sold at the LILYCOVE DEPARTMENT STORE (4F) instead. The ex-Rollout tutor
@ (Mauville) gives TM08 Bulk Up and the ex-Sleep Talk tutor (Fortree) gives TM85
@ Dream Eater, once each.
MauvilleCity_EventScript_RolloutTutor::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MAUVILLE_BULK_UP_TM, MauvilleCity_EventScript_BulkUpGiven
	msgbox MoveTutor_Text_BulkUpGive, MSGBOX_DEFAULT
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MAUVILLE_BULK_UP_TM
	goto MauvilleCity_EventScript_BulkUpGiven
	end

MauvilleCity_EventScript_BulkUpGiven::
	msgbox MoveTutor_Text_BulkUpGiven, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_PokemonCenter_1F_EventScript_FuryCutterTutor::
	msgbox MoveTutor_Text_NurseTeachesFuryCutter, MSGBOX_NPC
	end

LavaridgeTown_House_EventScript_MimicTutor::
	msgbox MoveTutor_Text_NurseTeachesMimic, MSGBOX_NPC
	end

FallarborTown_Mart_EventScript_MetronomeTutor::
	msgbox MoveTutor_Text_NurseTeachesMetronome, MSGBOX_NPC
	end

FortreeCity_House2_EventScript_SleepTalkTutor::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_FORTREE_DREAM_EATER_TM, FortreeCity_House2_EventScript_DreamEaterGiven
	msgbox MoveTutor_Text_DreamEaterGive, MSGBOX_DEFAULT
	giveitem ITEM_TM_DREAM_EATER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_FORTREE_DREAM_EATER_TM
	goto FortreeCity_House2_EventScript_DreamEaterGiven
	end

FortreeCity_House2_EventScript_DreamEaterGiven::
	msgbox MoveTutor_Text_DreamEaterGiven, MSGBOX_DEFAULT
	release
	end

LilycoveCity_DepartmentStoreRooftop_EventScript_SubstituteTutor::
	msgbox MoveTutor_Text_SubstituteTM, MSGBOX_NPC
	end

MossdeepCity_EventScript_DynamicPunchTutor::
	msgbox MoveTutor_Text_NurseTeachesDynamicPunch, MSGBOX_NPC
	end

SootopolisCity_PokemonCenter_1F_EventScript_DoubleEdgeTutor::
	msgbox MoveTutor_Text_NurseTeachesDoubleEdge, MSGBOX_NPC
	end

PacifidlogTown_PokemonCenter_1F_EventScript_ExplosionTutor::
	lock
	faceplayer
	@ R.O.W.E.: gives TM64 Explosion once instead of tutoring the move (the only source
	@ of TM64, so he keeps doing that; Explosion is TM-only, see noTutorMoves).
	goto_if_set FLAG_MOVE_TUTOR_TAUGHT_EXPLOSION, MoveTutor_EventScript_ExplosionTaught
	msgbox MoveTutor_Text_ExplosionTeach, MSGBOX_DEFAULT
	giveitem ITEM_TM_EXPLOSION
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_MOVE_TUTOR_TAUGHT_EXPLOSION
	goto MoveTutor_EventScript_ExplosionTaught
	end

MoveTutor_EventScript_ExplosionTaught::
	msgbox MoveTutor_Text_ExplosionTaught, MSGBOX_DEFAULT
	release
	end

MoveTutor_EventScript_OpenBox::
	chooseboxmon SELECT_PC_MON_MOVE_TUTOR
	waitstate
	lock
	faceplayer
	return

MoveTutor_EventScript_CanOnlyBeLearnedOnce::
	msgbox MoveTutor_Text_ThisMoveCanOnlyBeLearnedOnce, MSGBOX_YESNO
	return

MoveTutor_AfterChooseBoxMon::
	waitstate
	special CanTeachMoveBoxMon
	waitstate
	return
