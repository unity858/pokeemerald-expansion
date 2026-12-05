SootopolisCity_House1_MapScripts::
	.byte 0

@ Hack: gives TM52 Focus Blast (TM31 Brick Break in vanilla, now from the
@ Granite Cave 1F hiker). The flag keeps its vanilla name FLAG_RECEIVED_TM_BRICK_BREAK.
SootopolisCity_House1_EventScript_FocusBlastBlackBelt::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_BRICK_BREAK, SootopolisCity_House1_EventScript_ReceivedFocusBlast
	msgbox SootopolisCity_House1_Text_DevelopedThisTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_FOCUS_BLAST
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_BRICK_BREAK
	msgbox SootopolisCity_House1_Text_ExplainFocusBlast, MSGBOX_DEFAULT
	release
	end

SootopolisCity_House1_EventScript_ReceivedFocusBlast::
	msgbox SootopolisCity_House1_Text_ExplainFocusBlast, MSGBOX_DEFAULT
	release
	end

SootopolisCity_House1_EventScript_Kecleon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_NORMAL
	msgbox SootopolisCity_House1_Text_Kecleon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SootopolisCity_House1_Text_DevelopedThisTM:
	.string "For thirty years I've remained in\n"
	.string "SOOTOPOLIS honing my skills.\p"
	.string "I poured all of my focus into a\n"
	.string "single TM. I bequeath it to you!$"

SootopolisCity_House1_Text_ExplainFocusBlast:
	.string "TM52 contains FOCUS BLAST!\p"
	.string "It gathers every last bit of power\n"
	.string "into one blow. It may miss, but when\l"
	.string "it hits, nothing can stand before it!$"

SootopolisCity_House1_Text_Kecleon:
	.string "KECLEON: Puu puhyaah.$"

