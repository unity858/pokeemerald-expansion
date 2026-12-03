#include "global.h"
#include "event_data.h"
#include "test/battle.h"

// Hack: in Custom data mode Blast Burn, Hydro Cannon and Frenzy Plant are
// plain 100 power / 95 accuracy hits with no recharge turn
// (src/data/custom_move_stats.h, src/data/custom_move_effects.h).
// Vanilla mode keeps 150 power / 90 accuracy and the recharge turn.

// Plain loops: battle.h redefines PARAMETRIZE for battle tests only.
TEST("Starter beams: Custom-mode stats and effects, Vanilla unchanged")
{
    static const enum Move moves[] = { MOVE_BLAST_BURN, MOVE_HYDRO_CANNON, MOVE_FRENZY_PLANT };
    u32 j, custom;

    for (custom = 0; custom < 2; custom++)
    {
        if (custom)
            FlagSet(FLAG_CUSTOM_DATA_MODE);
        else
            FlagClear(FLAG_CUSTOM_DATA_MODE);

        for (j = 0; j < ARRAY_COUNT(moves); j++)
        {
            enum Move move = moves[j];
            EXPECT_EQ(GetMoveEffect(move), EFFECT_HIT);
            EXPECT_EQ(GetMovePP(move), 5);
            EXPECT_EQ(GetMoveCategory(move), DAMAGE_CATEGORY_SPECIAL);
            if (custom)
            {
                EXPECT_EQ(GetMovePower(move), 100);
                EXPECT_EQ(GetMoveAccuracy(move), 95);
                EXPECT_EQ(GetMoveAdditionalEffectCount(move), 0);
                EXPECT(!MoveHasAdditionalEffectSelf(move, MOVE_EFFECT_RECHARGE));
            }
            else
            {
                EXPECT_EQ(GetMovePower(move), 150);
                EXPECT_EQ(GetMoveAccuracy(move), 90);
                EXPECT(MoveHasAdditionalEffectSelf(move, MOVE_EFFECT_RECHARGE));
            }
        }
    }
    FlagClear(FLAG_CUSTOM_DATA_MODE);
}

SINGLE_BATTLE_TEST("Starter beams: Custom mode deals damage with no recharge turn")
{
    enum Move move;

    PARAMETRIZE { move = MOVE_BLAST_BURN; }
    PARAMETRIZE { move = MOVE_HYDRO_CANNON; }
    PARAMETRIZE { move = MOVE_FRENZY_PLANT; }

    GIVEN {
        FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT MESSAGE("Wobbuffet must recharge!");
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("Starter beams: Vanilla mode still needs a recharge turn")
{
    enum Move move;

    PARAMETRIZE { move = MOVE_BLAST_BURN; }
    PARAMETRIZE { move = MOVE_HYDRO_CANNON; }
    PARAMETRIZE { move = MOVE_FRENZY_PLANT; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { SKIP_TURN(player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        MESSAGE("Wobbuffet must recharge!");
    }
}

SINGLE_BATTLE_TEST("Starter beams: Custom mode does less damage than Vanilla (100 vs 150 power)", s16 damage)
{
    bool32 custom;

    PARAMETRIZE { custom = FALSE; }
    PARAMETRIZE { custom = TRUE; }

    GIVEN {
        if (custom)
            FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HYDRO_CANNON); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.67), results[1].damage);
    }
}

// The AI's "move has a downside" check reads the recharge from the move's
// additional effects. No Guard removes the accuracy difference, so with both
// moves KOing, Custom mode scores them the same and Vanilla prefers Water Gun.
AI_SINGLE_BATTLE_TEST("Starter beams: AI treats Hydro Cannon as a plain attack in Custom mode only")
{
    bool32 custom;

    PARAMETRIZE { custom = FALSE; }
    PARAMETRIZE { custom = TRUE; }

    GIVEN {
        if (custom)
            FLAG_SET(FLAG_CUSTOM_DATA_MODE);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MACHAMP) { Ability(ABILITY_NO_GUARD); Moves(MOVE_HYDRO_CANNON, MOVE_WATER_GUN); }
    } WHEN {
        if (custom)
            TURN { SCORE_EQ(opponent, MOVE_HYDRO_CANNON, MOVE_WATER_GUN); SEND_OUT(player, 1); }
        else
            TURN { SCORE_LT(opponent, MOVE_HYDRO_CANNON, MOVE_WATER_GUN); SEND_OUT(player, 1); }
    }
}
