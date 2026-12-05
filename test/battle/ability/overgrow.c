#include "global.h"
#include "event_data.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Overgrow boosts Grass-type moves in a pinch", s16 damage)
{
    u16 hp;
    PARAMETRIZE { hp = 99; }
    PARAMETRIZE { hp = 33; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_VINE_WHIP) == TYPE_GRASS);
        PLAYER(SPECIES_BULBASAUR) { Ability(ABILITY_OVERGROW); MaxHP(99); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_VINE_WHIP); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

// Hack: in Custom data mode Overgrow boosts Grass-type moves by 1.2x above 1/3 HP
// and by 1.5x at or below 1/3 HP (not stacked). Vanilla data mode keeps the
// original low-HP-only 1.5x boost.

SINGLE_BATTLE_TEST("Overgrow boosts Grass-type moves 1.5x in a pinch and 1.2x otherwise (Custom mode)", s16 damage)
{
    u16 hp;
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_CHLOROPHYLL; hp = 99; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; hp = 99; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; hp = 34; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; hp = 33; }
    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        ASSUME(GetMoveType(MOVE_VINE_WHIP) == TYPE_GRASS);
        PLAYER(SPECIES_BULBASAUR) { Ability(ability); MaxHP(99); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_VINE_WHIP); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.2), results[1].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.2), results[2].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Overgrow boosts Grass-type moves only in a pinch (Vanilla mode)", s16 damage)
{
    u16 hp;
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_CHLOROPHYLL; hp = 99; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; hp = 99; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; hp = 34; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; hp = 33; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_VINE_WHIP) == TYPE_GRASS);
        PLAYER(SPECIES_BULBASAUR) { Ability(ability); MaxHP(99); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_VINE_WHIP); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[0].damage, results[2].damage);
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Overgrow doesn't boost moves of other types", s16 damage)
{
    u16 hp;
    PARAMETRIZE { hp = 99; }
    PARAMETRIZE { hp = 33; }
    GIVEN {
        ASSUME(GetMoveType(MOVE_TACKLE) == TYPE_NORMAL);
        PLAYER(SPECIES_BULBASAUR) { Ability(ABILITY_OVERGROW); MaxHP(99); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
