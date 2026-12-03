#include "global.h"
#include "event_data.h"
#include "test/battle.h"

// Hack: in Custom data mode Fire, Grass and Water Pledge are Physical or
// Special depending on whether the user's Attack or Sp. Atk is higher, like
// Photon Geyser (custom_move_flags.h statBasedCategory, read by
// SetDynamicMoveCategory). The combined pledge attack uses the stats of the
// Pokemon that performs it (the second pledge user). Vanilla: always Special.

SINGLE_BATTLE_TEST("Custom pledges: Physical for a physical attacker (Counter works)")
{
    enum Move move;

    PARAMETRIZE { move = MOVE_FIRE_PLEDGE; }
    PARAMETRIZE { move = MOVE_GRASS_PLEDGE; }
    PARAMETRIZE { move = MOVE_WATER_PLEDGE; }

    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Attack(150); SpAttack(50); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_COUNTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COUNTER, opponent);
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("Custom pledges: Special for a special attacker (Mirror Coat works, Counter fails)")
{
    enum Move move, reply;

    PARAMETRIZE { move = MOVE_FIRE_PLEDGE;  reply = MOVE_MIRROR_COAT; }
    PARAMETRIZE { move = MOVE_GRASS_PLEDGE; reply = MOVE_MIRROR_COAT; }
    PARAMETRIZE { move = MOVE_WATER_PLEDGE; reply = MOVE_MIRROR_COAT; }
    PARAMETRIZE { move = MOVE_FIRE_PLEDGE;  reply = MOVE_COUNTER; }

    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Attack(50); SpAttack(150); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, reply); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        if (reply == MOVE_MIRROR_COAT)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_MIRROR_COAT, opponent);
            HP_BAR(player);
        }
        else
        {
            MESSAGE("The opposing Wobbuffet used Counter!");
            MESSAGE("But it failed!");
        }
    }
}

SINGLE_BATTLE_TEST("Custom pledges: Vanilla mode keeps them Special for a physical attacker (Counter fails)")
{
    GIVEN {
        ASSUME(GetMoveCategory(MOVE_FIRE_PLEDGE) == DAMAGE_CATEGORY_SPECIAL);
        PLAYER(SPECIES_WOBBUFFET) { Attack(150); SpAttack(50); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_PLEDGE); MOVE(opponent, MOVE_COUNTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, player);
        HP_BAR(opponent);
        MESSAGE("The opposing Wobbuffet used Counter!");
        MESSAGE("But it failed!");
    }
}

DOUBLE_BATTLE_TEST("Custom pledges: combined pledge uses the second user's higher attacking stat and still makes a rainbow")
{
    bool32 physical;

    PARAMETRIZE { physical = TRUE; }
    PARAMETRIZE { physical = FALSE; }

    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        // The first user's stats point the other way, so only the performer counts.
        PLAYER(SPECIES_WOBBUFFET) { Speed(4); Attack(physical ? 50 : 150); SpAttack(physical ? 150 : 50); }
        PLAYER(SPECIES_WYNAUT) { Speed(3); Attack(physical ? 150 : 50); SpAttack(physical ? 50 : 150); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(2); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_WATER_PLEDGE, target: opponentLeft);
               MOVE(playerRight, MOVE_FIRE_PLEDGE, target: opponentLeft);
               MOVE(opponentLeft, MOVE_COUNTER);
        }
    } SCENE {
        MESSAGE("Wobbuffet used Water Pledge!");
        MESSAGE("Wobbuffet is waiting for Wynaut's move…{PAUSE 16}");
        MESSAGE("Wynaut used Fire Pledge!");
        MESSAGE("The two moves have become one! It's a combined move!{PAUSE 16}");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_PLEDGE, playerRight);
        HP_BAR(opponentLeft);
        MESSAGE("A rainbow appeared in the sky on your side!");
        MESSAGE("The opposing Wobbuffet used Counter!");
        if (physical)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_COUNTER, opponentLeft);
            HP_BAR(playerRight);
        }
        else
        {
            MESSAGE("But it failed!");
        }
    }
}

SINGLE_BATTLE_TEST("Custom pledges: a physical attacker's pledge uses Attack vs Defense", s16 damage)
{
    bool32 custom;

    PARAMETRIZE { custom = FALSE; }
    PARAMETRIZE { custom = TRUE; }

    GIVEN {
        if (custom)
            FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Attack(300); SpAttack(20); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(50); SpDefense(300); }
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_PLEDGE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage * 10);
    }
}

// The AI's damage estimate (AI_CalcDamage) calls SetDynamicMoveCategory, so
// for a physical attacker into a high Sp. Def / low Def target it estimates
// Fire Pledge as physical in Custom mode (far more damage than in Vanilla).
AI_SINGLE_BATTLE_TEST("Custom pledges: AI damage estimate uses the stat-based category", s32 aiDamage)
{
    bool32 custom;

    PARAMETRIZE { custom = FALSE; }
    PARAMETRIZE { custom = TRUE; }

    GIVEN {
        if (custom)
            FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { Defense(50); SpDefense(300); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Attack(300); SpAttack(20); Moves(MOVE_FIRE_PLEDGE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_FIRE_PLEDGE); }
    } THEN {
        enum BattlerId battlerAtk = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum BattlerId battlerDef = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        results[i].aiDamage = gAiLogicData->simulatedDmg[battlerAtk][battlerDef][0].median;
    } FINALLY {
        EXPECT_GT(results[0].aiDamage, 0);
        EXPECT_GT(results[1].aiDamage, results[0].aiDamage * 10);
    }
}
