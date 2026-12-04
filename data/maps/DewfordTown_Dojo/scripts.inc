DewfordTown_Dojo_MapScripts::
	.byte 0

@ ---------------------------------------------------------------------------
@ Shop counter (1,3): Nature Mints, Ability Capsule, Iron Pill, Macho Brace, Power items.
@ ---------------------------------------------------------------------------
DewfordTown_Dojo_EventScript_MartClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart DewfordTown_Dojo_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
DewfordTown_Dojo_Pokemart:
	.2byte ITEM_LONELY_MINT
	.2byte ITEM_ADAMANT_MINT
	.2byte ITEM_NAUGHTY_MINT
	.2byte ITEM_BRAVE_MINT
	.2byte ITEM_BOLD_MINT
	.2byte ITEM_IMPISH_MINT
	.2byte ITEM_LAX_MINT
	.2byte ITEM_RELAXED_MINT
	.2byte ITEM_MODEST_MINT
	.2byte ITEM_MILD_MINT
	.2byte ITEM_RASH_MINT
	.2byte ITEM_QUIET_MINT
	.2byte ITEM_CALM_MINT
	.2byte ITEM_GENTLE_MINT
	.2byte ITEM_CAREFUL_MINT
	.2byte ITEM_SASSY_MINT
	.2byte ITEM_TIMID_MINT
	.2byte ITEM_HASTY_MINT
	.2byte ITEM_JOLLY_MINT
	.2byte ITEM_NAIVE_MINT
	.2byte ITEM_SERIOUS_MINT
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_IRON_PILL
	.2byte ITEM_MACHO_BRACE
	.2byte ITEM_POWER_WEIGHT
	.2byte ITEM_POWER_BRACER
	.2byte ITEM_POWER_BELT
	.2byte ITEM_POWER_LENS
	.2byte ITEM_POWER_BAND
	.2byte ITEM_POWER_ANKLET
	pokemartlistend

@ ---------------------------------------------------------------------------
@ Counter (2,3): 2 Yellow Shards -> 1 Ability Patch, repeatable.
@ ---------------------------------------------------------------------------
DewfordTown_Dojo_EventScript_AbilityPatchTrader::
	lock
	faceplayer
	msgbox DewfordTown_Dojo_Text_AbilityPatchIntro, MSGBOX_DEFAULT
	checkitem ITEM_YELLOW_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_Dojo_EventScript_NotEnoughShards
	msgbox DewfordTown_Dojo_Text_AbilityPatchConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DewfordTown_Dojo_EventScript_AbilityPatchDecline
	checkitemspace ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_Dojo_EventScript_AbilityPatchBagFull
	removeitem ITEM_YELLOW_SHARD, 2
	msgbox DewfordTown_Dojo_Text_HandedOverShards, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	msgbox DewfordTown_Dojo_Text_AbilityPatchThanks, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_NotEnoughShards::
	msgbox DewfordTown_Dojo_Text_NotEnoughShards, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_AbilityPatchBagFull::
	msgbox DewfordTown_Dojo_Text_AbilityPatchBagFull, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_AbilityPatchDecline::
	msgbox DewfordTown_Dojo_Text_AbilityPatchDecline, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Counter (3,3): Hyper Training for 1 Bottle Cap. Every IV becomes 31, except
@ Attack, which becomes 31 or 0 (player's choice). Specials in src/field_specials.c.
@ ---------------------------------------------------------------------------
DewfordTown_Dojo_EventScript_HyperTrainer::
	lock
	faceplayer
	specialvar VAR_RESULT, DewfordDojo_IsPerfectIvMode
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_Dojo_EventScript_HyperTrainPerfectIvMode
	msgbox DewfordTown_Dojo_Text_HyperTrainIntro, MSGBOX_DEFAULT
	checkitem ITEM_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_Dojo_EventScript_NoBottleCap
	msgbox DewfordTown_Dojo_Text_HyperTrainConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DewfordTown_Dojo_EventScript_HyperTrainDecline
	msgbox DewfordTown_Dojo_Text_HyperTrainWhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, DewfordTown_Dojo_EventScript_HyperTrainDecline
	specialvar VAR_RESULT, DewfordDojo_CanHyperTrainMon
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_Dojo_EventScript_HyperTrainEgg
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	message DewfordTown_Dojo_Text_HyperTrainAttackChoice
	waitmessage
	dynmultipush DewfordTown_Dojo_Text_Attack31, 0
	dynmultipush DewfordTown_Dojo_Text_Attack0, 1
	dynmultipush gText_Cancel, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, DewfordTown_Dojo_EventScript_HyperTrainAttack31
	case 1, DewfordTown_Dojo_EventScript_HyperTrainAttack0
	goto DewfordTown_Dojo_EventScript_HyperTrainDecline
	end

DewfordTown_Dojo_EventScript_HyperTrainAttack31::
	setvar VAR_0x8005, 31
	goto DewfordTown_Dojo_EventScript_HyperTrain
	end

DewfordTown_Dojo_EventScript_HyperTrainAttack0::
	setvar VAR_0x8005, 0
	goto DewfordTown_Dojo_EventScript_HyperTrain
	end

DewfordTown_Dojo_EventScript_HyperTrain::
	specialvar VAR_RESULT, DewfordDojo_HyperTrainMon
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_Dojo_EventScript_HyperTrainNothingToDo
	removeitem ITEM_BOTTLE_CAP
	msgbox DewfordTown_Dojo_Text_HyperTrainStart, MSGBOX_DEFAULT
	playfanfare MUS_LEVEL_UP
	waitfanfare
	msgbox DewfordTown_Dojo_Text_HyperTrainDone, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_HyperTrainNothingToDo::
	msgbox DewfordTown_Dojo_Text_HyperTrainNothingToDo, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_HyperTrainEgg::
	msgbox DewfordTown_Dojo_Text_HyperTrainEgg, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_NoBottleCap::
	msgbox DewfordTown_Dojo_Text_NoBottleCap, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_HyperTrainDecline::
	msgbox DewfordTown_Dojo_Text_HyperTrainDecline, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_HyperTrainPerfectIvMode::
	msgbox DewfordTown_Dojo_Text_HyperTrainPerfectIvMode, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Platform (11,2): one training battle per day. FLAG_DAILY_DEWFORD_DOJO_BATTLE is
@ cleared by the daily flag reset (ClearDailyFlags). The trainer flag is cleared
@ before and after the battle so trainerbattle never treats her as already beaten.
@ ---------------------------------------------------------------------------
DewfordTown_Dojo_EventScript_TrainingPartner::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_DEWFORD_DOJO_BATTLE, DewfordTown_Dojo_EventScript_TrainingPartnerDone
	msgbox DewfordTown_Dojo_Text_TrainingPartnerOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DewfordTown_Dojo_EventScript_TrainingPartnerDecline
	msgbox DewfordTown_Dojo_Text_TrainingPartnerIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_DEWFORD_DOJO_BATTLE_GIRL
	trainerbattle_no_intro TRAINER_DEWFORD_DOJO_BATTLE_GIRL, DewfordTown_Dojo_Text_TrainingPartnerDefeat
	cleartrainerflag TRAINER_DEWFORD_DOJO_BATTLE_GIRL
	setflag FLAG_DAILY_DEWFORD_DOJO_BATTLE
	msgbox DewfordTown_Dojo_Text_TrainingPartnerPostBattle, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_TrainingPartnerDecline::
	msgbox DewfordTown_Dojo_Text_TrainingPartnerDecline, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_TrainingPartnerDone::
	msgbox DewfordTown_Dojo_Text_TrainingPartnerComeBackTomorrow, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Platform (7,2): free EV reset. Sets one chosen EV of a party POKeMON to 0.
@ VAR_0x8005 holds the stat id: 0 HP, 1 Atk, 2 Def, 3 Speed, 4 SpAtk, 5 SpDef
@ (same order as the EV data). Specials in src/field_specials.c.
@ ---------------------------------------------------------------------------
DewfordTown_Dojo_EventScript_EvResetter::
	lock
	faceplayer
	msgbox DewfordTown_Dojo_Text_EvResetIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DewfordTown_Dojo_EventScript_EvResetDecline
	msgbox DewfordTown_Dojo_Text_EvResetWhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, DewfordTown_Dojo_EventScript_EvResetDecline
	specialvar VAR_RESULT, DewfordDojo_CanHyperTrainMon
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_Dojo_EventScript_EvResetEgg
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	message DewfordTown_Dojo_Text_EvResetWhichStat
	waitmessage
	dynmultipush DewfordTown_Dojo_Text_StatHP, 0
	dynmultipush DewfordTown_Dojo_Text_StatAtk, 1
	dynmultipush DewfordTown_Dojo_Text_StatDef, 2
	dynmultipush DewfordTown_Dojo_Text_StatSpAtk, 4
	dynmultipush DewfordTown_Dojo_Text_StatSpDef, 5
	dynmultipush DewfordTown_Dojo_Text_StatSpeed, 3
	dynmultipush gText_Cancel, 6
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	goto_if_ge VAR_RESULT, 6, DewfordTown_Dojo_EventScript_EvResetDecline
	copyvar VAR_0x8005, VAR_RESULT
	specialvar VAR_RESULT, DewfordDojo_GetSelectedEv
	goto_if_eq VAR_RESULT, 0, DewfordTown_Dojo_EventScript_EvResetAlreadyZero
	msgbox DewfordTown_Dojo_Text_EvResetConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DewfordTown_Dojo_EventScript_EvResetDecline
	special DewfordDojo_ResetSelectedEv
	msgbox DewfordTown_Dojo_Text_EvResetStart, MSGBOX_DEFAULT
	playse SE_M_DETECT
	waitse
	msgbox DewfordTown_Dojo_Text_EvResetDone, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_EvResetAlreadyZero::
	msgbox DewfordTown_Dojo_Text_EvResetAlreadyZero, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_EvResetEgg::
	msgbox DewfordTown_Dojo_Text_EvResetEgg, MSGBOX_DEFAULT
	release
	end

DewfordTown_Dojo_EventScript_EvResetDecline::
	msgbox DewfordTown_Dojo_Text_EvResetDecline, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ Texts
@ ---------------------------------------------------------------------------
DewfordTown_Dojo_Text_AbilityPatchIntro:
	.string "Have you heard of the Ability Patch?\p"
	.string "It awakens a POKéMON's Hidden\n"
	.string "Ability!\p"
	.string "I'll make you one for two Yellow\n"
	.string "Shards. As many as you like!$"

DewfordTown_Dojo_Text_NotEnoughShards:
	.string "Oh, you don't have two Yellow Shards.\n"
	.string "Come back when you've found two!$"

DewfordTown_Dojo_Text_AbilityPatchConfirm:
	.string "Trade two Yellow Shards for one\n"
	.string "Ability Patch?$"

DewfordTown_Dojo_Text_HandedOverShards:
	.string "{PLAYER} handed over two\n"
	.string "Yellow Shards.$"

DewfordTown_Dojo_Text_AbilityPatchThanks:
	.string "Use it well! Come back whenever you\n"
	.string "have more Yellow Shards.$"

DewfordTown_Dojo_Text_AbilityPatchBagFull:
	.string "Oh, your BAG is full. Make some room\n"
	.string "and come back!$"

DewfordTown_Dojo_Text_AbilityPatchDecline:
	.string "No? Come back anytime!$"

DewfordTown_Dojo_Text_HyperTrainIntro:
	.string "I do Hyper Training!\p"
	.string "Give me a Bottle Cap, and I'll train\n"
	.string "one of your POKéMON to its absolute\l"
	.string "peak. All its IVs become perfect!\p"
	.string "Except Attack, if you want: a special\n"
	.string "attacker is better off with 0 Attack.\p"
	.string "It takes less damage from Foul Play\n"
	.string "and from hitting itself in confusion.$"

DewfordTown_Dojo_Text_NoBottleCap:
	.string "Oh, you don't have a Bottle Cap.\n"
	.string "Come back when you find one!$"

DewfordTown_Dojo_Text_HyperTrainConfirm:
	.string "Do you want me to Hyper Train one\n"
	.string "of your POKéMON for a Bottle Cap?$"

DewfordTown_Dojo_Text_HyperTrainWhichMon:
	.string "Which POKéMON should I train?$"

DewfordTown_Dojo_Text_HyperTrainEgg:
	.string "That's an Egg! I can't train an Egg.$"

DewfordTown_Dojo_Text_HyperTrainAttackChoice:
	.string "What should {STR_VAR_1}'s Attack\n"
	.string "IV be?$"

DewfordTown_Dojo_Text_Attack31:
	.string "Attack 31$"

DewfordTown_Dojo_Text_Attack0:
	.string "Attack 0$"

DewfordTown_Dojo_Text_HyperTrainStart:
	.string "{PLAYER} handed over a Bottle Cap.\p"
	.string "All right, {STR_VAR_1}!\n"
	.string "Let's train!$"

DewfordTown_Dojo_Text_HyperTrainDone:
	.string "{STR_VAR_1} reached its peak!\p"
	.string "Come back if you have more\n"
	.string "Bottle Caps!$"

DewfordTown_Dojo_Text_HyperTrainNothingToDo:
	.string "Hmm… {STR_VAR_1}'s IVs are already\n"
	.string "exactly like that.\p"
	.string "Keep your Bottle Cap!$"

DewfordTown_Dojo_Text_HyperTrainDecline:
	.string "No? Come back anytime!$"

DewfordTown_Dojo_Text_HyperTrainPerfectIvMode:
	.string "I do Hyper Training!\p"
	.string "…Huh? Your POKéMON already have\n"
	.string "perfect IVs. There's nothing left\l"
	.string "for me to train!$"

DewfordTown_Dojo_Text_TrainingPartnerOffer:
	.string "I'm looking for a sparring partner!\n"
	.string "How about a training battle?$"

DewfordTown_Dojo_Text_TrainingPartnerIntro:
	.string "All right! Don't hold back!$"

DewfordTown_Dojo_Text_TrainingPartnerDefeat:
	.string "Whew! That was a good workout!$"

DewfordTown_Dojo_Text_TrainingPartnerPostBattle:
	.string "Thanks for the training! I'll be\n"
	.string "ready for a rematch tomorrow!$"

DewfordTown_Dojo_Text_TrainingPartnerDecline:
	.string "No? Come back if you change\n"
	.string "your mind!$"

DewfordTown_Dojo_Text_TrainingPartnerComeBackTomorrow:
	.string "My POKéMON need to rest after our\n"
	.string "training. Come back tomorrow!$"

DewfordTown_Dojo_Text_EvResetIntro:
	.string "Training builds up a POKéMON's\n"
	.string "base stats, its Effort Values.\p"
	.string "But sometimes it trains the wrong\n"
	.string "thing! I can wipe one stat's effort\l"
	.string "clean so you can start over.\p"
	.string "It's free! Want me to give it a try?$"

DewfordTown_Dojo_Text_EvResetWhichMon:
	.string "Which POKéMON should I work with?$"

DewfordTown_Dojo_Text_EvResetEgg:
	.string "That's an Egg! It hasn't done any\n"
	.string "training yet.$"

DewfordTown_Dojo_Text_EvResetWhichStat:
	.string "Which of {STR_VAR_1}'s stats\n"
	.string "should I reset?$"

DewfordTown_Dojo_Text_StatHP:
	.string "HP$"

DewfordTown_Dojo_Text_StatAtk:
	.string "Attack$"

DewfordTown_Dojo_Text_StatDef:
	.string "Defense$"

DewfordTown_Dojo_Text_StatSpAtk:
	.string "Sp. Atk$"

DewfordTown_Dojo_Text_StatSpDef:
	.string "Sp. Def$"

DewfordTown_Dojo_Text_StatSpeed:
	.string "Speed$"

DewfordTown_Dojo_Text_EvResetAlreadyZero:
	.string "Hmm… {STR_VAR_1} hasn't put any\n"
	.string "effort into {STR_VAR_2} yet.\p"
	.string "There's nothing for me to reset!$"

DewfordTown_Dojo_Text_EvResetConfirm:
	.string "Reset all of {STR_VAR_1}'s effort\n"
	.string "in {STR_VAR_2}?$"

DewfordTown_Dojo_Text_EvResetStart:
	.string "All right, {STR_VAR_1}!\n"
	.string "Shake it all out!$"

DewfordTown_Dojo_Text_EvResetDone:
	.string "{STR_VAR_1}'s {STR_VAR_2} effort is\n"
	.string "back to zero!\p"
	.string "Come back anytime you need a\n"
	.string "fresh start!$"

DewfordTown_Dojo_Text_EvResetDecline:
	.string "No? Come back anytime!$"
