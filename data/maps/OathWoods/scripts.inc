@ Oath Woods, off Route 136 (modelled on B2W2's Pledge Grove).
@ Keldeo (Ordinary Form) is a hack static at (8,7) (STATIC_ENC_KELDEO, data/scripts/hack_statics.inc).
@ It only appears with the 8th badge (FLAG_BADGE08_GET) and with Cobalion, Terrakion and
@ Virizion all in the party (IsSwordsOfJusticeInParty, eggs don't count), checked on map load.
@ The old man at (15,7) teaches Secret Sword for free to the first Keldeo in the party that
@ doesn't know it yet (see OathWoods_EventScript_OldMan).

OathWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OathWoods_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, OathWoods_OnResume
	.byte 0

OathWoods_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HackStatic_EventScript_TryRemoveCaughtMon
	end

OathWoods_OnTransition::
	call OathWoods_EventScript_SetupKeldeo
	@ The Keldeo that runs during the old man's lesson is only added by his script.
	setflag FLAG_TEMP_5
	end

OathWoods_EventScript_SetupKeldeo::
	setflag FLAG_TEMP_HIDE_STATIC_MON
	specialvar VAR_RESULT, IsSwordsOfJusticeInParty
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setupstaticenc STATIC_ENC_KELDEO, FLAG_TEMP_HIDE_STATIC_MON, FLAG_BADGE08_GET
	return

OathWoods_EventScript_Keldeo::
	staticencounter STATIC_ENC_KELDEO, SPECIES_KELDEO

@ Secret Sword tutor. Picks the first Keldeo (not an egg) in the party that doesn't know it,
@ then the usual move-learning flow (forget a move if it knows four). Before the "learned"
@ message, that Keldeo (same sprite, shiny or not; the follower is hidden meanwhile) runs
@ from (13,6) along the open row 6 to (8,6), below the rocks and above the static Keldeo
@ at (8,7), and back. The player is always next to the old man, so never on that path.
@ Learning it switches Keldeo to Resolute Form (OathWoods_TeachSecretSword).
OathWoods_EventScript_OldMan::
	lock
	faceplayer
	specialvar VAR_RESULT, OathWoods_FindKeldeoForSecretSword
	goto_if_eq VAR_RESULT, 0, OathWoods_EventScript_OldManNoKeldeo
	goto_if_eq VAR_RESULT, 1, OathWoods_EventScript_OldManAlreadyKnows
	copyvar VAR_0x8006, VAR_RESULT
	msgbox OathWoods_Text_OldManOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OathWoods_EventScript_OldManDeclined
	setvar VAR_0x8005, MAX_MON_MOVES
	goto_if_eq VAR_0x8006, 3, OathWoods_EventScript_AskForgetMove
	goto OathWoods_EventScript_TeachSecretSword
	end

OathWoods_EventScript_AskForgetMove::
	msgbox OathWoods_Text_NeedsToReplaceMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OathWoods_EventScript_StopTeaching
	msgbox OathWoods_Text_WhichMoveToForget, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special OathWoods_ChooseMoveToForget
	waitstate
	goto_if_eq VAR_0x8005, MAX_MON_MOVES, OathWoods_EventScript_StopTeaching
	special OathWoods_BufferMoveToForget
	message OathWoods_Text_OneTwoAnd
	waitmessage
	playse SE_BALL_BOUNCE_1
	msgbox OathWoods_Text_PoofForgotMove, MSGBOX_DEFAULT
	goto OathWoods_EventScript_TeachSecretSword
	end

OathWoods_EventScript_StopTeaching::
	msgbox OathWoods_Text_StopTeaching, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OathWoods_EventScript_AskForgetMove
	msgbox OathWoods_Text_DidNotLearn, MSGBOX_DEFAULT
	goto OathWoods_EventScript_OldManDeclined
	end

OathWoods_EventScript_TeachSecretSword::
	msgbox OathWoods_Text_OldManShowResolve, MSGBOX_DEFAULT
	closemessage
	hidefollower
	addobject LOCALID_OATH_WOODS_TUTOR_KELDEO
	applymovement LOCALID_OATH_WOODS_TUTOR_KELDEO, OathWoods_Movement_KeldeoRun
	waitmovement 0
	removeobject LOCALID_OATH_WOODS_TUTOR_KELDEO
	specialvar VAR_RESULT, OathWoods_TeachSecretSword
	copyvar VAR_0x8006, VAR_RESULT
	playfanfare MUS_LEVEL_UP
	message OathWoods_Text_LearnedSecretSword
	waitmessage
	waitfanfare
	waitbuttonpress
	call_if_eq VAR_0x8006, TRUE, OathWoods_EventScript_ResoluteForm
	msgbox OathWoods_Text_OldManTaught, MSGBOX_DEFAULT
	release
	end

OathWoods_EventScript_ResoluteForm::
	msgbox OathWoods_Text_ResoluteForm, MSGBOX_DEFAULT
	return

OathWoods_EventScript_OldManNoKeldeo::
	msgbox OathWoods_Text_OldManNoKeldeo, MSGBOX_DEFAULT
	release
	end

OathWoods_EventScript_OldManAlreadyKnows::
	msgbox OathWoods_Text_OldManAlreadyKnows, MSGBOX_DEFAULT
	release
	end

OathWoods_EventScript_OldManDeclined::
	msgbox OathWoods_Text_OldManDeclined, MSGBOX_DEFAULT
	release
	end

@ (13,6) -> (8,6), look up at the rocks, -> (13,6).
OathWoods_Movement_KeldeoRun:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_up
	delay_16
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end
