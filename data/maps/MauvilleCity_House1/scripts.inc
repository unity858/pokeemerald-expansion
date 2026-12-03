MauvilleCity_House1_MapScripts::
	.byte 0

@ Hack: no longer gives Rock Smash (TM129 comes from the Route 116 Tunneler's
@ Rest House); he only explains the TM. Talking to him still clears the
@ Route 111 tip guy, as in vanilla.
MauvilleCity_House1_EventScript_RockSmashDude::
	lock
	faceplayer
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
	msgbox MauvilleCity_House1_Text_ImRockSmashDude, MSGBOX_DEFAULT
	msgbox MauvilleCity_House1_Text_ExplainRockSmash, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_Text_ImRockSmashDude:
	.string "Woohoo!\p"
	.string "I hear people call me the ROCK SMASH\n"
	.string "GUY, but I find that sort of degrading.\p"
	.string "I think I deserve a bit more respect,\n"
	.string "like maybe the ROCK SMASH DUDE.\p"
	.string "Woohoo!\p"
	.string "Anyways, your POKéMON look pretty\n"
	.string "strong.\p"
	.string "I like that!\n"
	.string "Here, let me tell you something!$"

MauvilleCity_House1_Text_ExplainRockSmash:
	.string "It's all about the ROCK SMASH TM.\p"
	.string "In battle, ROCK SMASH can lower\n"
	.string "the target's DEFENSE.\p"
	.string "And if you come across large boulders\n"
	.string "that block your path…\p"
	.string "Well, with the DYNAMO BADGE, any\n"
	.string "POKéMON that can learn ROCK SMASH\l"
	.string "can smash them right out of your way!\p"
	.string "Oh, yes, if you smash a rock, a POKéMON\n"
	.string "could come flying out of hiding.\p"
	.string "Yes, sir! Smash rocks aside, I say!\n"
	.string "Woohoo!$"
