#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Snow Cloak prevents damage from hail")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GLACEON) { Ability(ABILITY_SNOW_CLOAK); }
    } WHEN {
        TURN { MOVE(player, MOVE_HAIL); MOVE(opponent, MOVE_SKILL_SWAP); }
    } SCENE {
        NONE_OF { HP_BAR(player); }
    }
}

// Hack (evasion clause, all data modes): Snow Cloak no longer raises evasion
// in hail or snow; it only keeps the hail immunity.
SINGLE_BATTLE_TEST("Snow Cloak doesn't increase evasion during hail or snow")
{
    enum Move weatherMove;
    PARAMETRIZE { weatherMove = MOVE_HAIL; }
    PARAMETRIZE { weatherMove = MOVE_SNOWSCAPE; }
    PASSES_RANDOMLY(5, 5, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_POUND) == 100);
        PLAYER(SPECIES_GLACEON) { Ability(ABILITY_SNOW_CLOAK); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, weatherMove); }
        TURN { MOVE(opponent, MOVE_POUND); }
    } SCENE {
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Snow Cloak's holder takes no hail damage")
{
    GIVEN {
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_SNOW_CLOAK); } // not Ice type
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_HAIL); }
        TURN {}
    } SCENE {
        NONE_OF { HP_BAR(player); }
    }
}
