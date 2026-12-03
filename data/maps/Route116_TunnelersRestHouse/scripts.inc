Route116_TunnelersRestHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route116_TunnelersRestHouse_OnTransition
	.byte 0

Route116_TunnelersRestHouse_OnTransition:
	setflag FLAG_LANDMARK_TUNNELERS_REST_HOUSE
	end

Route116_TunnelersRestHouse_EventScript_Tunneler1::
	msgbox Route116_TunnelersRestHouse_Text_WeHadToStopBoring, MSGBOX_NPC
	end

@ Hack: gives TM129 Rock Smash once (FLAG_RECEIVED_HM_ROCK_SMASH, no longer
@ used by the Mauville Rock Smash Dude). Before the Rusturf Tunnel is cleared
@ he asks first (NO = ask again later); afterwards he just hands it over.
Route116_TunnelersRestHouse_EventScript_Tunneler2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_ROCK_SMASH, Route116_TunnelersRestHouse_EventScript_ExplainRockSmash
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, Route116_TunnelersRestHouse_EventScript_TunnelClearGiveRockSmash
	msgbox Route116_TunnelersRestHouse_Text_ManDiggingHisWayToVerdanturf, MSGBOX_DEFAULT
	msgbox Route116_TunnelersRestHouse_Text_GaveUpBoringWouldYouLikeToTry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route116_TunnelersRestHouse_EventScript_DeclineRockSmash
	goto Route116_TunnelersRestHouse_EventScript_GiveRockSmash
	end

Route116_TunnelersRestHouse_EventScript_TunnelClearGiveRockSmash::
	msgbox Route116_TunnelersRestHouse_Text_TunnelClearYouCanHaveIt, MSGBOX_DEFAULT
	goto Route116_TunnelersRestHouse_EventScript_GiveRockSmash
	end

Route116_TunnelersRestHouse_EventScript_GiveRockSmash::
	giveitem ITEM_TM_ROCK_SMASH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_ROCK_SMASH
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
	goto Route116_TunnelersRestHouse_EventScript_ExplainRockSmash
	end

Route116_TunnelersRestHouse_EventScript_ExplainRockSmash::
	msgbox Route116_TunnelersRestHouse_Text_ExplainRockSmash, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_EventScript_DeclineRockSmash::
	release
	end

Route116_TunnelersRestHouse_EventScript_Tunneler3::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, Route116_TunnelersRestHouse_EventScript_TunnelOpened
	msgbox Route116_TunnelersRestHouse_Text_GetToVerdanturfWithoutTunnel, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_EventScript_TunnelOpened::
	msgbox Route116_TunnelersRestHouse_Text_TunnelHasGoneThrough, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_Text_WeHadToStopBoring:
	.string "That RUSTURF TUNNEL there…\p"
	.string "At first, we had a huge work crew boring\n"
	.string "through rock with the latest machinery.\l"
	.string "But, we had to stop.\p"
	.string "It turns out that we would have had\n"
	.string "a negative effect on wild POKéMON in\l"
	.string "the area.\p"
	.string "So, we've got nothing to do but loll\n"
	.string "around here doing nothing.$"

Route116_TunnelersRestHouse_Text_ManDiggingHisWayToVerdanturf:
	.string "There's a man digging his way to\n"
	.string "VERDANTURF all by his lonesome.\l"
	.string "He's desperate to get through.\p"
	.string "He says that if he digs little by little\n"
	.string "without using machines, he won't\l"
	.string "disturb POKéMON, and he'll avoid\l"
	.string "harming the natural environment.\p"
	.string "I wonder if he made it through yet.$"

Route116_TunnelersRestHouse_Text_GaveUpBoringWouldYouLikeToTry:
	.string "I gave up boring quite awhile ago.\p"
	.string "Since you have POKéMON, would you\n"
	.string "like to try?$"

Route116_TunnelersRestHouse_Text_TunnelClearYouCanHaveIt:
	.string "Oh, the TUNNEL is clear now?\p"
	.string "I guess I don't have any use for\n"
	.string "this then, so you can have it.$"

Route116_TunnelersRestHouse_Text_ExplainRockSmash:
	.string "That TM contains ROCK SMASH.\p"
	.string "If you have the DYNAMO BADGE, any\n"
	.string "POKéMON that can learn ROCK SMASH\l"
	.string "can smash boulders in your way.\p"
	.string "Have fun smashing rocks for me!$"

Route116_TunnelersRestHouse_Text_GetToVerdanturfWithoutTunnel:
	.string "To get to VERDANTURF without using\n"
	.string "this TUNNEL, you'd have to cross the\l"
	.string "sea to DEWFORD, sail on to SLATEPORT,\l"
	.string "then travel through MAUVILLE.$"

Route116_TunnelersRestHouse_Text_TunnelHasGoneThrough:
	.string "Did you hear? The TUNNEL to VERDANTURF\n"
	.string "has gone through!\p"
	.string "Sometimes, if you hope strongly enough,\n"
	.string "dreams do come true.$"

