#include "global.h"
#include "test/battle.h"

// Hack (evasion clause, all data modes): Bright Powder and Lax Incense have no
// effect in battle (HOLD_EFFECT_NONE). Lax Incense still makes Wobbuffet eggs
// hatch as Wynaut.
ASSUMPTIONS
{
    ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
}

SINGLE_BATTLE_TEST("Bright Powder and Lax Incense don't lower the attacker's accuracy")
{
    enum Item item;
    PARAMETRIZE { item = ITEM_BRIGHT_POWDER; }
    PARAMETRIZE { item = ITEM_LAX_INCENSE; }
    PASSES_RANDOMLY(5, 5, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetItemHoldEffect(item) == HOLD_EFFECT_NONE);
        PLAYER(SPECIES_WOBBUFFET) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        HP_BAR(player);
    }
}
