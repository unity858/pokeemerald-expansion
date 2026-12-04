#include "global.h"
#include "event_data.h"
#include "test/battle.h"

// Hack: in Custom data mode the legendaries' signature type items boost
// their types by 30% instead of 20% (src/battle_util.c, CalcMoveBasePowerAfterModifiers
// hold effect switch, signatureItemModifier). Holder restrictions are kept;
// Silvally's Memories only boost for Silvally in Custom mode. Vanilla mode is
// unchanged (orbs/Soul Dew 20% for their species, Memories 20% for any holder).

// Each test: [0] Vanilla no item, [1] Vanilla item, [2] Custom no item, [3] Custom item.
#define SIGNATURE_ITEM_PARAMS(_species, _item, _move)                                       \
    PARAMETRIZE { species = _species; item = ITEM_NONE; move = _move; custom = FALSE; }   \
    PARAMETRIZE { species = _species; item = _item;     move = _move; custom = FALSE; }   \
    PARAMETRIZE { species = _species; item = ITEM_NONE; move = _move; custom = TRUE; }    \
    PARAMETRIZE { species = _species; item = _item;     move = _move; custom = TRUE; }

// The boost multiplies base power, so the damage ratio is only approximately
// 1.2 / 1.3 after the damage formula's rounding: check it within +-3%.
#define EXPECT_BOOST(noItem, withItem, percent)                  \
    do {                                                         \
        EXPECT_GE((withItem) * 100, (noItem) * ((percent) - 3)); \
        EXPECT_LE((withItem) * 100, (noItem) * ((percent) + 3)); \
    } while (0)

#define SIGNATURE_ITEM_BATTLE                                                           \
    GIVEN {                                                                             \
        if (custom)                                                                     \
            FLAG_SET(FLAG_CUSTOM_DATA_MODE);                                            \
        else /* FLAG_SET is only cleared after the last PARAMETRIZE */                  \
            FlagClear(FLAG_CUSTOM_DATA_MODE);                                           \
        PLAYER(species) { Attack(150); SpAttack(150); Item(item); Moves(move); }       \
        OPPONENT(SPECIES_WOBBUFFET);                                                    \
    } WHEN {                                                                            \
        TURN { MOVE(player, move); }                                                    \
    } SCENE {                                                                           \
        ANIMATION(ANIM_TYPE_MOVE, move, player);                                        \
        HP_BAR(opponent, captureDamage: &results[i].damage);                            \
    }

SINGLE_BATTLE_TEST("Signature items: Dialga's Adamant Orb / Crystal boost 20% in Vanilla, 30% in Custom", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    SIGNATURE_ITEM_PARAMS(SPECIES_DIALGA, ITEM_ADAMANT_ORB, MOVE_DRAGON_CLAW)
    SIGNATURE_ITEM_PARAMS(SPECIES_DIALGA, ITEM_ADAMANT_ORB, MOVE_FLASH_CANNON)
    SIGNATURE_ITEM_PARAMS(SPECIES_DIALGA_ORIGIN, ITEM_ADAMANT_CRYSTAL, MOVE_DRAGON_CLAW)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        for (u32 j = 0; j < 12; j += 4)
        {
            EXPECT_BOOST(results[j + 0].damage, results[j + 1].damage, 120);
            EXPECT_BOOST(results[j + 2].damage, results[j + 3].damage, 130);
        }
    }
}

SINGLE_BATTLE_TEST("Signature items: Palkia's Lustrous Orb / Globe boost 20% in Vanilla, 30% in Custom", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    SIGNATURE_ITEM_PARAMS(SPECIES_PALKIA, ITEM_LUSTROUS_ORB, MOVE_DRAGON_CLAW)
    SIGNATURE_ITEM_PARAMS(SPECIES_PALKIA, ITEM_LUSTROUS_ORB, MOVE_SURF)
    SIGNATURE_ITEM_PARAMS(SPECIES_PALKIA_ORIGIN, ITEM_LUSTROUS_GLOBE, MOVE_SURF)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        for (u32 j = 0; j < 12; j += 4)
        {
            EXPECT_BOOST(results[j + 0].damage, results[j + 1].damage, 120);
            EXPECT_BOOST(results[j + 2].damage, results[j + 3].damage, 130);
        }
    }
}

SINGLE_BATTLE_TEST("Signature items: Giratina's Griseous Orb / Core boost 20% in Vanilla, 30% in Custom", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    SIGNATURE_ITEM_PARAMS(SPECIES_GIRATINA, ITEM_GRISEOUS_ORB, MOVE_SHADOW_CLAW)
    SIGNATURE_ITEM_PARAMS(SPECIES_GIRATINA, ITEM_GRISEOUS_ORB, MOVE_DRAGON_CLAW)
    SIGNATURE_ITEM_PARAMS(SPECIES_GIRATINA_ORIGIN, ITEM_GRISEOUS_CORE, MOVE_SHADOW_CLAW)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        for (u32 j = 0; j < 12; j += 4)
        {
            EXPECT_BOOST(results[j + 0].damage, results[j + 1].damage, 120);
            EXPECT_BOOST(results[j + 2].damage, results[j + 3].damage, 130);
        }
    }
}

SINGLE_BATTLE_TEST("Signature items: Soul Dew boosts the Latis 20% in Vanilla, 30% in Custom", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    SIGNATURE_ITEM_PARAMS(SPECIES_LATIOS, ITEM_SOUL_DEW, MOVE_DRAGON_CLAW)
    SIGNATURE_ITEM_PARAMS(SPECIES_LATIAS, ITEM_SOUL_DEW, MOVE_PSYCHIC)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        for (u32 j = 0; j < 8; j += 4)
        {
            EXPECT_BOOST(results[j + 0].damage, results[j + 1].damage, 120);
            EXPECT_BOOST(results[j + 2].damage, results[j + 3].damage, 130);
        }
    }
}

SINGLE_BATTLE_TEST("Signature items: Memories boost Silvally 20% in Vanilla, 30% in Custom", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    // Any move of the Memory's type is boosted (Multi-Attack takes the same
    // moveType check, but its type changes without the Memory, so it can't be
    // compared against "no item" here).
    SIGNATURE_ITEM_PARAMS(SPECIES_SILVALLY_FIRE, ITEM_FIRE_MEMORY, MOVE_FLAMETHROWER)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        EXPECT_BOOST(results[0].damage, results[1].damage, 120);
        EXPECT_BOOST(results[2].damage, results[3].damage, 130);
    }
}

SINGLE_BATTLE_TEST("Signature items: Memories boost any holder in Vanilla, only Silvally in Custom", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    SIGNATURE_ITEM_PARAMS(SPECIES_WOBBUFFET, ITEM_FIRE_MEMORY, MOVE_FLAMETHROWER)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        EXPECT_BOOST(results[0].damage, results[1].damage, 120);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Signature items: Custom mode keeps the holder restriction", s16 damage)
{
    u32 species; enum Item item; enum Move move; bool32 custom;

    SIGNATURE_ITEM_PARAMS(SPECIES_WOBBUFFET, ITEM_ADAMANT_ORB, MOVE_DRAGON_CLAW)
    SIGNATURE_ITEM_PARAMS(SPECIES_WOBBUFFET, ITEM_SOUL_DEW, MOVE_PSYCHIC)

    SIGNATURE_ITEM_BATTLE
    FINALLY {
        for (u32 j = 0; j < 8; j += 4)
        {
            EXPECT_EQ(results[j + 0].damage, results[j + 1].damage);
            EXPECT_EQ(results[j + 2].damage, results[j + 3].damage);
        }
    }
}
