#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/flags.h"

// linkedTeachables / extraTeachables / customExtraTeachables in
// src/data/pokemon/special_movesets.json (make_teachables.py and
// make_custom_learnsets.py).

static bool32 SpeciesKnowsMoveSomehow(enum Species species, enum Move move)
{
    u32 i;
    const struct LevelUpMove *lvl = GetSpeciesLevelUpLearnset(species);
    const u16 *eggs = GetSpeciesEggMoves(species);

    if (CanLearnTeachableMove(species, move))
        return TRUE;
    for (i = 0; lvl[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (lvl[i].move == move)
            return TRUE;
    }
    for (i = 0; eggs[i] != MOVE_UNAVAILABLE; i++)
    {
        if (eggs[i] == move)
            return TRUE;
    }
    return FALSE;
}

static void SetCustomMode(bool32 custom)
{
#ifdef FLAG_CUSTOM_DATA_MODE
    if (custom)
        FlagSet(FLAG_CUSTOM_DATA_MODE);
    else
        FlagClear(FLAG_CUSTOM_DATA_MODE);
#endif
}

TEST("Jump Kick and High Jump Kick learners can learn the other one as a teachable move in both data modes")
{
    bool32 custom = FALSE;
    enum Species species;
    u32 failures = 0;

    PARAMETRIZE { custom = FALSE; }
#ifdef FLAG_CUSTOM_DATA_MODE
    PARAMETRIZE { custom = TRUE; }
#endif
    SetCustomMode(custom);

    for (species = SPECIES_NONE + 1; species < SPECIES_EGG; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        if (SpeciesKnowsMoveSomehow(species, MOVE_JUMP_KICK) && !CanLearnTeachableMove(species, MOVE_HIGH_JUMP_KICK))
        {
            DebugPrintf("%S learns Jump Kick but not High Jump Kick", GetSpeciesName(species));
            failures++;
        }
        if (SpeciesKnowsMoveSomehow(species, MOVE_HIGH_JUMP_KICK) && !CanLearnTeachableMove(species, MOVE_JUMP_KICK))
        {
            DebugPrintf("%S learns High Jump Kick but not Jump Kick", GetSpeciesName(species));
            failures++;
        }
    }
    SetCustomMode(FALSE);
    EXPECT_EQ(failures, 0);
}

TEST("Rapidash, Galarian Rapidash and Cinderace can learn Jump Kick and High Jump Kick in both data modes")
{
    bool32 custom = FALSE;
    enum Species species = SPECIES_NONE;

    PARAMETRIZE { custom = FALSE; species = SPECIES_RAPIDASH; }
    PARAMETRIZE { custom = FALSE; species = SPECIES_RAPIDASH_GALAR; }
    PARAMETRIZE { custom = FALSE; species = SPECIES_CINDERACE; }
#ifdef FLAG_CUSTOM_DATA_MODE
    PARAMETRIZE { custom = TRUE; species = SPECIES_RAPIDASH; }
    PARAMETRIZE { custom = TRUE; species = SPECIES_RAPIDASH_GALAR; }
    PARAMETRIZE { custom = TRUE; species = SPECIES_CINDERACE; }
#endif
    SetCustomMode(custom);
    EXPECT(CanLearnTeachableMove(species, MOVE_JUMP_KICK));
    EXPECT(CanLearnTeachableMove(species, MOVE_HIGH_JUMP_KICK));
    SetCustomMode(FALSE);
}

#ifdef FLAG_CUSTOM_DATA_MODE
TEST("Delphox can learn Thunderbolt, Ice Beam and Aura Sphere in Custom mode")
{
    SetCustomMode(TRUE);
    EXPECT(CanLearnTeachableMove(SPECIES_DELPHOX, MOVE_THUNDERBOLT));
    EXPECT(CanLearnTeachableMove(SPECIES_DELPHOX, MOVE_ICE_BEAM));
    EXPECT(CanLearnTeachableMove(SPECIES_DELPHOX, MOVE_AURA_SPHERE));
    SetCustomMode(FALSE);
}
#endif
