#include "global.h"
#include "battle_anim_scripts.h"
#include "event_data.h"
#include "test/battle.h"

// Hack: in Custom data mode Dive is a 95 power / 100 accuracy one-turn hit
// (EFFECT_HIT, src/data/custom_move_effects.h + custom_move_stats.h): no
// charge turn, no semi-invulnerable underwater state, no "hid underwater"
// message, and its animation is gBattleAnimMove_DiveOneTurn (dive down +
// attack in the same turn). Vanilla mode keeps the two-turn Dive.

TEST("Custom Dive: stats, effect and animation per data mode")
{
    u32 custom;

    for (custom = 0; custom < 2; custom++)
    {
        if (custom)
            FlagSet(FLAG_CUSTOM_DATA_MODE);
        else
            FlagClear(FLAG_CUSTOM_DATA_MODE);

        EXPECT_EQ(GetMoveAccuracy(MOVE_DIVE), 100);
        if (custom)
        {
            EXPECT_EQ(GetMoveEffect(MOVE_DIVE), EFFECT_HIT);
            EXPECT_EQ(GetMovePower(MOVE_DIVE), 95);
            EXPECT(GetMoveAnimationScript(MOVE_DIVE) == gBattleAnimMove_DiveOneTurn);
        }
        else
        {
            EXPECT_EQ(GetMoveEffect(MOVE_DIVE), EFFECT_SEMI_INVULNERABLE);
            EXPECT_EQ(GetMovePower(MOVE_DIVE), 80);
            EXPECT(GetMoveAnimationScript(MOVE_DIVE) == gBattleAnimMove_Dive);
        }
    }
    FlagClear(FLAG_CUSTOM_DATA_MODE);
}

SINGLE_BATTLE_TEST("Custom Dive: hits on the turn it is used with no hid-underwater message")
{
    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_DIVE); MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NOT MESSAGE("Wobbuffet hid underwater!");
        MESSAGE("Wobbuffet used Dive!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DIVE, player);
        HP_BAR(opponent);
        // Not semi-invulnerable: the slower foe's Tackle still hits.
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player);
        // Not locked into a second turn.
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ((u32)player->volatiles.semiInvulnerable, STATE_NONE);
    }
}

SINGLE_BATTLE_TEST("Custom Dive: Surf after Dive does normal damage (no underwater state)", s16 damage)
{
    enum Move playerMove;

    PARAMETRIZE { playerMove = MOVE_CELEBRATE; }
    PARAMETRIZE { playerMove = MOVE_DIVE; }

    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        ASSUME(MoveDamagesUnderWater(MOVE_SURF));
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, playerMove); MOVE(opponent, MOVE_SURF); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SURF, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Custom Dive: Power Herb is not consumed")
{
    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_POWER_HERB); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DIVE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_EFFECT, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DIVE, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_POWER_HERB);
    }
}

SINGLE_BATTLE_TEST("Custom Dive: Gulp Missile Cramorant changes form on the Dive hit")
{
    u32 hp;
    enum Species species;

    PARAMETRIZE { hp = 250; species = SPECIES_CRAMORANT_GULPING; }
    PARAMETRIZE { hp = 100; species = SPECIES_CRAMORANT_GORGING; }

    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_CRAMORANT) { Ability(ABILITY_GULP_MISSILE); HP(hp); MaxHP(250); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DIVE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DIVE, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FORM_CHANGE_INSTANT, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->species, species);
    }
}

SINGLE_BATTLE_TEST("Custom Dive: Vanilla mode keeps the two-turn semi-invulnerable Dive")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_DIVE); MOVE(opponent, MOVE_TACKLE); }
        TURN { SKIP_TURN(player); }
    } SCENE {
        MESSAGE("Wobbuffet used Dive!");
        MESSAGE("Wobbuffet hid underwater!");
        NONE_OF {
            HP_BAR(opponent);
            HP_BAR(player);
        }
        MESSAGE("Wobbuffet used Dive!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DIVE, player);
        HP_BAR(opponent);
    }
}
