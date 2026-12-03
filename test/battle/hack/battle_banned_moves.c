#include "global.h"
#include "test/battle.h"
#include "constants/battle_banned_moves.h"

// Hack: moves banned in battle (IsMoveBattleBanned, generated from bannedMoves +
// battleBannedKeepLearnable in src/data/pokemon/special_movesets.json).
// A Pokémon can still know them (Flash for the field), but can't select them.
// Only direct selection is banned: Metronome, Sleep Talk and the other move
// callers can still call them.

TEST("The battle ban list holds the OHKO, evasion, Swagger and Flash bans")
{
    u32 move, count = 0;
    for (move = MOVE_NONE + 1; move < MOVES_COUNT; move++)
    {
        if (GetMoveEffect(move) == EFFECT_OHKO)
            EXPECT(IsMoveBattleBanned(move));
        if (IsMoveBattleBanned(move))
            count++;
    }
    EXPECT_EQ(count, BATTLE_BANNED_MOVES_COUNT);
    EXPECT(IsMoveBattleBanned(MOVE_FISSURE));
    EXPECT(IsMoveBattleBanned(MOVE_GUILLOTINE));
    EXPECT(IsMoveBattleBanned(MOVE_HORN_DRILL));
    EXPECT(IsMoveBattleBanned(MOVE_SHEER_COLD));
    EXPECT(IsMoveBattleBanned(MOVE_DOUBLE_TEAM));
    EXPECT(IsMoveBattleBanned(MOVE_MINIMIZE));
    EXPECT(IsMoveBattleBanned(MOVE_SWAGGER));
    EXPECT(IsMoveBattleBanned(MOVE_FLASH));
    EXPECT(!IsMoveBattleBanned(MOVE_TACKLE));
}

// bannedMoves are dropped from TMs/tutors/teachables by make_teachables.py, but
// level-up and egg lists are hand-written C: this catches leftovers to remove.
TEST("No species learns a move from bannedMoves by level-up, egg or teachable learnset")
{
    u32 species, i;
    for (species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        const struct LevelUpMove *levelUp;
        const u16 *egg, *teachable;
        if (!IsSpeciesEnabled(species))
            continue;
        levelUp = GetSpeciesLevelUpLearnset(species);
        egg = GetSpeciesEggMoves(species);
        teachable = GetSpeciesTeachableLearnset(species);
        if (levelUp != NULL)
        {
            for (i = 0; levelUp[i].move != LEVEL_UP_MOVE_END; i++)
            {
                if (IsMoveInLearnsetBanList(levelUp[i].move))
                    Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: species %d level-up learns banned move %d", gTestRunnerState.test->filename, __LINE__, species, levelUp[i].move);
            }
        }
        if (egg != NULL)
        {
            for (i = 0; egg[i] != MOVE_UNAVAILABLE; i++)
            {
                if (IsMoveInLearnsetBanList(egg[i]))
                    Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: species %d has banned egg move %d", gTestRunnerState.test->filename, __LINE__, species, egg[i]);
            }
        }
        if (teachable != NULL)
        {
            for (i = 0; teachable[i] != MOVE_UNAVAILABLE; i++)
            {
                if (IsMoveInLearnsetBanList(teachable[i]))
                    Test_ExitWithResult(TEST_RESULT_FAIL, __LINE__, "%s:%d: species %d can be taught banned move %d", gTestRunnerState.test->filename, __LINE__, species, teachable[i]);
            }
        }
    }
}

SINGLE_BATTLE_TEST("Battle-banned moves can't be selected in battle")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_FLASH; }
    PARAMETRIZE { move = MOVE_FISSURE; }
    PARAMETRIZE { move = MOVE_GUILLOTINE; }
    PARAMETRIZE { move = MOVE_HORN_DRILL; }
    PARAMETRIZE { move = MOVE_SHEER_COLD; }
    PARAMETRIZE { move = MOVE_DOUBLE_TEAM; }
    PARAMETRIZE { move = MOVE_MINIMIZE; }
    PARAMETRIZE { move = MOVE_SWAGGER; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(move, MOVE_TACKLE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, move, allowed: FALSE); MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    }
}

SINGLE_BATTLE_TEST("Battle-banned moves can't be selected as a Z-Move")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_DOUBLE_TEAM; }
    PARAMETRIZE { move = MOVE_MINIMIZE; }
    PARAMETRIZE { move = MOVE_HORN_DRILL; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(move, MOVE_TACKLE); Item(ITEM_NORMALIUM_Z); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, move, gimmick: GIMMICK_Z_MOVE, allowed: FALSE); MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    }
}

SINGLE_BATTLE_TEST("Battle-banned moves can't be selected as a Max Move")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_FISSURE, MOVE_TACKLE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FISSURE, gimmick: GIMMICK_DYNAMAX, allowed: FALSE); MOVE(player, MOVE_TACKLE, gimmick: GIMMICK_DYNAMAX); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Wobbuffet used Max Strike!");
        NOT MESSAGE("Wobbuffet used Max Quake!");
    }
}

SINGLE_BATTLE_TEST("A Pokémon that only knows a battle-banned move uses Struggle")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_FLASH; }
    PARAMETRIZE { move = MOVE_SHEER_COLD; }
    PARAMETRIZE { move = MOVE_DOUBLE_TEAM; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(move); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { FORCED_MOVE(player); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STRUGGLE, player);
    }
}

SINGLE_BATTLE_TEST("A Pokémon whose only move with PP left is battle-banned uses Struggle")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_GUILLOTINE; }
    PARAMETRIZE { move = MOVE_MINIMIZE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({move, 5}, {MOVE_TACKLE, 0}, {MOVE_SCRATCH, 0}, {MOVE_POUND, 0}); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { FORCED_MOVE(player); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STRUGGLE, player);
    }
}

AI_SINGLE_BATTLE_TEST("AI never chooses battle-banned moves")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_FLASH; }
    PARAMETRIZE { move = MOVE_FISSURE; }
    PARAMETRIZE { move = MOVE_HORN_DRILL; }
    PARAMETRIZE { move = MOVE_DOUBLE_TEAM; }
    PARAMETRIZE { move = MOVE_MINIMIZE; }
    PARAMETRIZE { move = MOVE_SWAGGER; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(move, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    }
}

WILD_BATTLE_TEST("Wild Pokémon never choose battle-banned moves")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_FLASH; }
    PARAMETRIZE { move = MOVE_SHEER_COLD; }
    PARAMETRIZE { move = MOVE_DOUBLE_TEAM; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(move, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, move, opponent);
    }
}

SINGLE_BATTLE_TEST("Metronome can call a battle-banned move")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_METRONOME); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_METRONOME, WITH_RNG(RNG_METRONOME, MOVE_DOUBLE_TEAM)); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_METRONOME, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DOUBLE_TEAM, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_EVASION], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Sleep Talk can call a battle-banned move")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); Moves(MOVE_SLEEP_TALK, MOVE_FLASH); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SLEEP_TALK); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_TALK, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLASH, player);
    }
}
