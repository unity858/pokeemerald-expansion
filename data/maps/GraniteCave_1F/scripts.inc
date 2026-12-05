GraniteCave_1F_MapScripts::
	.byte 0

@ Hack: the hiker gives TM31 Brick Break (he gave HM05 Flash in vanilla, then only
@ advice). The flag keeps its vanilla name FLAG_RECEIVED_HM_FLASH.
GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedBrickBreak
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_TM_BRICK_BREAK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainBrickBreak, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedBrickBreak::
	msgbox GraniteCave_1F_Text_ExplainBrickBreak, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he ought\n"
	.string "to be all right, but…\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here, take this TM with you.$"

GraniteCave_1F_Text_ExplainBrickBreak:
	.string "TM31 contains BRICK BREAK.\p"
	.string "This cave is full of ROCK-type\n"
	.string "POKéMON like GEODUDE and ONIX.\p"
	.string "A FIGHTING-type move like BRICK BREAK\n"
	.string "works really well against them!\p"
	.string "And if the dark gets to you, a POKéMON\n"
	.string "that can learn FLASH can light it up.\l"
	.string "You need DEWFORD's GYM BADGE, though.$"
