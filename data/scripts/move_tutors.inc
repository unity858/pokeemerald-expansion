@ Former Swagger tutor. Swagger is banned in this hack, so he no longer teaches it.
SlateportCity_PokemonFanClub_EventScript_SwaggerTutor::
	msgbox MoveTutor_Text_SwaggerTeach, MSGBOX_NPC
	end

@ Former overworld move tutors. Their moves are taught by the Move Nurse in every
@ POKéMON CENTER now (extraTutors in src/data/pokemon/special_movesets.json), so each
@ NPC only points there. Sleep Talk and Substitute are TM-only (noTutorMoves), so those
@ two point to the TMs sold at the LILYCOVE DEPARTMENT STORE (4F) instead.
MauvilleCity_EventScript_RolloutTutor::
	msgbox MoveTutor_Text_NurseTeachesRollout, MSGBOX_NPC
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
	msgbox MoveTutor_Text_SleepTalkTM, MSGBOX_NPC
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
