FallarborTown_MoveRelearnersHouse_MapScripts::
	.byte 0

@ Trades a type-boosting item for that type's Plate or Z-Crystal (repeatable, 1 for 1).
@ The item table and the specials are in src/field_specials.c / src/data/type_item_trades.h.
FallarborTown_MoveRelearnersHouse_EventScript_ItemTrader::
	lock
	faceplayer
	msgbox FallarborTown_MoveRelearnersHouse_Text_IntroduceTrade, MSGBOX_DEFAULT
	specialvar VAR_RESULT, TypeItemTrader_PushOwnedItems
	goto_if_eq VAR_RESULT, 0, FallarborTown_MoveRelearnersHouse_EventScript_NoTypeItems
	message FallarborTown_MoveRelearnersHouse_Text_WhichItem
	waitmessage
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	copyvar VAR_0x8004, VAR_RESULT
	specialvar VAR_RESULT, TypeItemTrader_GetTrade
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_Cancel
	bufferitemname STR_VAR_1, VAR_0x8004
	@ No Normal Plate, so a Silk Scarf always gets Normalium Z
	goto_if_eq VAR_0x8005, ITEM_NONE, FallarborTown_MoveRelearnersHouse_EventScript_Confirm
	bufferitemname STR_VAR_2, VAR_0x8005
	bufferitemname STR_VAR_3, VAR_0x8006
	message FallarborTown_MoveRelearnersHouse_Text_PlateOrZCrystal
	waitmessage
	dynmultipush FallarborTown_MoveRelearnersHouse_Text_StrVar2, 0
	dynmultipush FallarborTown_MoveRelearnersHouse_Text_StrVar3, 1
	dynmultipush gText_Cancel, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case 0, FallarborTown_MoveRelearnersHouse_EventScript_ChosePlate
	case 1, FallarborTown_MoveRelearnersHouse_EventScript_Confirm
	goto FallarborTown_MoveRelearnersHouse_EventScript_Cancel
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChosePlate::
	copyvar VAR_0x8006, VAR_0x8005
	goto FallarborTown_MoveRelearnersHouse_EventScript_Confirm
	end

@ VAR_0x8004 = type item, VAR_0x8006 = reward
FallarborTown_MoveRelearnersHouse_EventScript_Confirm::
	bufferitemname STR_VAR_2, VAR_0x8006
	msgbox FallarborTown_MoveRelearnersHouse_Text_ConfirmTrade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_MoveRelearnersHouse_EventScript_Cancel
	removeitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_Cancel
	msgbox FallarborTown_MoveRelearnersHouse_Text_HandedOverItem, MSGBOX_DEFAULT
	giveitem VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_BagFull
	msgbox FallarborTown_MoveRelearnersHouse_Text_ThanksForTrading, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_EventScript_BagFull::
	additem VAR_0x8004
	bufferitemname STR_VAR_1, VAR_0x8004
	msgbox FallarborTown_MoveRelearnersHouse_Text_GiveItemBack, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_EventScript_NoTypeItems::
	msgbox FallarborTown_MoveRelearnersHouse_Text_NoTypeItems, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_EventScript_Cancel::
	msgbox FallarborTown_MoveRelearnersHouse_Text_ComeBackAnytime, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_Text_IntroduceTrade:
	.string "I collect items that power up moves\n"
	.string "of one type, like Charcoal or\l"
	.string "Mystic Water.\p"
	.string "Give me one, and I'll trade you that\n"
	.string "type's Plate or Z-Crystal for it.$"

FallarborTown_MoveRelearnersHouse_Text_NoTypeItems:
	.string "Hm… You don't have any items like\n"
	.string "that on you.\p"
	.string "Come back when you find one.$"

FallarborTown_MoveRelearnersHouse_Text_WhichItem:
	.string "Which item will you trade?$"

FallarborTown_MoveRelearnersHouse_Text_PlateOrZCrystal:
	.string "A {STR_VAR_1}! For that, I can give\n"
	.string "you a {STR_VAR_2} or a {STR_VAR_3}.$"

FallarborTown_MoveRelearnersHouse_Text_StrVar2:
	.string "{STR_VAR_2}$"

FallarborTown_MoveRelearnersHouse_Text_StrVar3:
	.string "{STR_VAR_3}$"

FallarborTown_MoveRelearnersHouse_Text_ConfirmTrade:
	.string "So you'll trade your {STR_VAR_1}\n"
	.string "for a {STR_VAR_2}?$"

FallarborTown_MoveRelearnersHouse_Text_HandedOverItem:
	.string "{PLAYER} handed over the\n"
	.string "{STR_VAR_1}.$"

FallarborTown_MoveRelearnersHouse_Text_ThanksForTrading:
	.string "A fine trade! Bring me more\n"
	.string "of those anytime.$"

FallarborTown_MoveRelearnersHouse_Text_GiveItemBack:
	.string "No room for it, huh? Here, take\n"
	.string "your {STR_VAR_1} back.$"

FallarborTown_MoveRelearnersHouse_Text_ComeBackAnytime:
	.string "Changed your mind? Come back\n"
	.string "anytime.$"
