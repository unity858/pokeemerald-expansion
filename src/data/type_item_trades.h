// Fallarbor Town trader (FallarborTown_MoveRelearnersHouse): hand over a type-boosting item,
// get that type's Plate or Z-Crystal. Normal has no Plate, so Silk Scarf only gives Normalium Z.
// The list shown to the player follows this order.
static const struct TypeItemTrade
{
    u16 typeItem;
    u16 plate;
    u16 zCrystal;
} sTypeItemTrades[] =
{
    { ITEM_SILK_SCARF,     ITEM_NONE,          ITEM_NORMALIUM_Z   },
    { ITEM_CHARCOAL,       ITEM_FLAME_PLATE,   ITEM_FIRIUM_Z      },
    { ITEM_MYSTIC_WATER,   ITEM_SPLASH_PLATE,  ITEM_WATERIUM_Z    },
    { ITEM_MAGNET,         ITEM_ZAP_PLATE,     ITEM_ELECTRIUM_Z   },
    { ITEM_MIRACLE_SEED,   ITEM_MEADOW_PLATE,  ITEM_GRASSIUM_Z    },
    { ITEM_NEVER_MELT_ICE, ITEM_ICICLE_PLATE,  ITEM_ICIUM_Z       },
    { ITEM_BLACK_BELT,     ITEM_FIST_PLATE,    ITEM_FIGHTINIUM_Z  },
    { ITEM_POISON_BARB,    ITEM_TOXIC_PLATE,   ITEM_POISONIUM_Z   },
    { ITEM_SOFT_SAND,      ITEM_EARTH_PLATE,   ITEM_GROUNDIUM_Z   },
    { ITEM_SHARP_BEAK,     ITEM_SKY_PLATE,     ITEM_FLYINIUM_Z    },
    { ITEM_TWISTED_SPOON,  ITEM_MIND_PLATE,    ITEM_PSYCHIUM_Z    },
    { ITEM_FAIRY_FEATHER,  ITEM_PIXIE_PLATE,   ITEM_FAIRIUM_Z     },
    { ITEM_METAL_COAT,     ITEM_IRON_PLATE,    ITEM_STEELIUM_Z    },
    { ITEM_DRAGON_FANG,    ITEM_DRACO_PLATE,   ITEM_DRAGONIUM_Z   },
    { ITEM_SILVER_POWDER,  ITEM_INSECT_PLATE,  ITEM_BUGINIUM_Z    },
    { ITEM_HARD_STONE,     ITEM_STONE_PLATE,   ITEM_ROCKIUM_Z     },
    { ITEM_SPELL_TAG,      ITEM_SPOOKY_PLATE,  ITEM_GHOSTIUM_Z    },
    { ITEM_BLACK_GLASSES,  ITEM_DREAD_PLATE,   ITEM_DARKINIUM_Z   },
};
