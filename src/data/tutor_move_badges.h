#ifndef GUARD_DATA_TUTOR_MOVE_BADGES_H
#define GUARD_DATA_TUTOR_MOVE_BADGES_H

// ============================================================================
// Pokemon Center Move Nurse: Tutor move unlocks by Hoenn badge count
// ============================================================================
//
// The Move Nurse (left of the healing machine in every Pokemon Center,
// data/scripts/move_nurse.inc) teaches Tutor moves for free. Each Tutor move
// unlocks once the player owns at least this many Hoenn Gym Badges
// (FLAG_BADGE01_GET .. FLAG_BADGE08_GET, counted, so gym order doesn't matter).
//
// HOW TO EDIT
//   * Change the number after a move to 0-8 to move it into that badge group.
//       0 = available from the start (no badges needed)
//       1 = after the first gym ... 8 = after the eighth gym.
//   * With 8 badges every Tutor move is unlocked, whatever its value here.
//   * A Tutor move missing from this table uses TUTOR_MOVE_DEFAULT_BADGES
//     below (the first line fills every entry with it; the lines after it
//     override that).
//   * Listing a move here does NOT make it a Tutor move. The moves on offer
//     come from GetTutorMoves() in src/pokemon.c: gTutorMoves in Vanilla data
//     mode, gCustomTutorMoves in Custom data mode. Both hold the same list
//     (overworld tutors + extraTutors in src/data/pokemon/special_movesets.json,
//     minus noTutorMoves), and a Pokemon only sees the ones in its own
//     teachable learnset. The comment on each line is the move's type and
//     category.
//   * When no Tutor move is unlocked yet, the nurse says Tutor moves aren't
//     available yet. When the chosen Pokemon has nothing unlocked to learn
//     but could learn a higher-tier move, she asks to come back with more
//     badges.
// ============================================================================

#define TUTOR_MOVE_DEFAULT_BADGES 1

// The range initializer below is overridden by the per-move lines on purpose.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Woverride-init"
static const u8 sTutorMoveBadgeRequirements[MOVES_COUNT] =
{
    [0 ... MOVES_COUNT - 1]  = TUTOR_MOVE_DEFAULT_BADGES,
    [MOVE_AQUA_TAIL]         = 4, // Water, Physical
    [MOVE_BLAST_BURN]        = 6, // Fire, Special
    [MOVE_BODY_PRESS]        = 3, // Fighting, Physical
    [MOVE_BODY_SLAM]         = 3, // Normal, Physical
    [MOVE_BOUNCE]            = 3, // Flying, Physical
    [MOVE_BREAKING_SWIPE]    = 1, // Dragon, Physical
    [MOVE_BUG_BITE]          = 1, // Bug, Physical
    [MOVE_CLOSE_COMBAT]      = 6, // Fighting, Physical
    [MOVE_COUNTER]           = 0, // Fighting, Physical
    [MOVE_DARKEST_LARIAT]    = 4, // Dark, Physical
    [MOVE_DEFENSE_CURL]      = 0, // Normal, Status
    [MOVE_DEFOG]             = 1, // Flying, Status
    [MOVE_DOUBLE_EDGE]       = 6, // Normal, Physical
    [MOVE_DRACO_METEOR]      = 7, // Dragon, Special
    [MOVE_DRILL_RUN]         = 3, // Ground, Physical
    [MOVE_DUAL_WINGBEAT]     = 4, // Flying, Physical
    [MOVE_DYNAMIC_PUNCH]     = 3, // Fighting, Physical
    [MOVE_ELECTROWEB]        = 0, // Electric, Special
    [MOVE_ENDURE]            = 2, // Normal, Status
    [MOVE_FIRE_FANG]         = 1, // Fire, Physical
    [MOVE_FIRE_PLEDGE]       = 3, // Fire, Special
    [MOVE_FIRE_PUNCH]        = 2, // Fire, Physical
    [MOVE_FLIP_TURN]         = 3, // Water, Physical
    [MOVE_FOUL_PLAY]         = 4, // Dark, Physical
    [MOVE_FRENZY_PLANT]      = 6, // Grass, Special
    [MOVE_FURY_CUTTER]       = 0, // Bug, Physical
    [MOVE_GRASS_PLEDGE]      = 3, // Grass, Special
    [MOVE_GRASSY_GLIDE]      = 5, // Grass, Physical
    [MOVE_HEAL_BELL]         = 0, // Normal, Status
    [MOVE_HEAT_WAVE]         = 5, // Fire, Special
    [MOVE_HIGH_HORSEPOWER]   = 6, // Ground, Physical
    [MOVE_HIGH_JUMP_KICK]    = 7, // Fighting, Physical
    [MOVE_HYDRO_CANNON]      = 6, // Water, Special
    [MOVE_HYPER_VOICE]       = 3, // Normal, Special
    [MOVE_ICE_FANG]          = 1, // Ice, Physical
    [MOVE_ICE_PUNCH]         = 2, // Ice, Physical
    [MOVE_ICY_WIND]          = 0, // Ice, Special
    [MOVE_JUMP_KICK]         = 3, // Fighting, Physical
    [MOVE_KNOCK_OFF]         = 4, // Dark, Physical
    [MOVE_MAGIC_COAT]        = 1, // Psychic, Status
    [MOVE_MEGA_KICK]         = 5, // Normal, Physical
    [MOVE_MEGA_PUNCH]        = 2, // Normal, Physical
    [MOVE_METRONOME]         = 0, // Normal, Status
    [MOVE_MIMIC]             = 0, // Normal, Status
    [MOVE_MUD_SLAP]          = 0, // Ground, Special
    [MOVE_OUTRAGE]           = 6, // Dragon, Physical
    [MOVE_PAIN_SPLIT]        = 3, // Normal, Status
    [MOVE_RECYCLE]           = 0, // Normal, Status
    [MOVE_ROLLOUT]           = 0, // Rock, Physical
    [MOVE_SEED_BOMB]         = 2, // Grass, Physical
    [MOVE_SEISMIC_TOSS]      = 1, // Fighting, Physical
    [MOVE_SIGNAL_BEAM]       = 2, // Bug, Special
    [MOVE_SNORE]             = 1, // Normal, Special
    [MOVE_SOFT_BOILED]       = 5, // Normal, Status
    [MOVE_SOLAR_BLADE]       = 5, // Grass, Physical
    [MOVE_STEEL_BEAM]        = 5, // Steel, Special
    [MOVE_STOMPING_TANTRUM]  = 2, // Ground, Physical
    [MOVE_SUPERPOWER]        = 5, // Fighting, Physical
    [MOVE_SWIFT]             = 0, // Normal, Special
    [MOVE_TAILWIND]          = 3, // Flying, Status
    [MOVE_THUNDER_FANG]      = 1, // Electric, Physical
    [MOVE_THUNDER_PUNCH]     = 2, // Electric, Physical
    [MOVE_TRIPLE_AXEL]       = 6, // Ice, Physical
    [MOVE_VOLT_TACKLE]       = 7, // Electric, Physical
    [MOVE_WATER_PLEDGE]      = 3, // Water, Special
    [MOVE_WHIRLPOOL]         = 0, // Water, Special
    [MOVE_ZEN_HEADBUTT]      = 2, // Psychic, Physical
};

#pragma GCC diagnostic pop

#endif // GUARD_DATA_TUTOR_MOVE_BADGES_H
