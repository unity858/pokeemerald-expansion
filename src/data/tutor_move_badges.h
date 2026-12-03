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
//   * Change the number after a move to 1-8 to move it into that badge group.
//       1 = after the first gym ... 8 = after the eighth gym.
//   * With 8 badges every Tutor move is unlocked, whatever its value here.
//   * A Tutor move missing from this table (or set to 0) uses
//     TUTOR_MOVE_DEFAULT_BADGES below.
//   * Listing a move here does NOT make it a Tutor move. The moves on offer
//     come from GetTutorMoves() in src/pokemon.c: gTutorMoves in Vanilla data
//     mode, gCustomTutorMoves in Custom data mode. Both hold the same list
//     (overworld tutors + extraTutors in src/data/pokemon/special_movesets.json,
//     minus noTutorMoves), and a Pokemon only sees the ones in its own
//     teachable learnset. The comment on each line is the move's type and
//     category.
//   * With 0 badges, or when no Tutor move is unlocked yet, the nurse says
//     Tutor moves aren't available yet.
//
// For now every Tutor move is in group 1 (unlocked after the first gym).
// ============================================================================

#define TUTOR_MOVE_DEFAULT_BADGES 1

static const u8 sTutorMoveBadgeRequirements[MOVES_COUNT] =
{
    [MOVE_BLAST_BURN]        = 1, // Fire, Special
    [MOVE_BODY_PRESS]        = 1, // Fighting, Physical
    [MOVE_BODY_SLAM]         = 1, // Normal, Physical
    [MOVE_BREAKING_SWIPE]    = 1, // Dragon, Physical
    [MOVE_CLOSE_COMBAT]      = 1, // Fighting, Physical
    [MOVE_COUNTER]           = 1, // Fighting, Physical
    [MOVE_DEFENSE_CURL]      = 1, // Normal, Status
    [MOVE_DEFOG]             = 1, // Flying, Status
    [MOVE_DOUBLE_EDGE]       = 1, // Normal, Physical
    [MOVE_DRACO_METEOR]      = 1, // Dragon, Special
    [MOVE_DRAGON_PULSE]      = 1, // Dragon, Special
    [MOVE_DRILL_RUN]         = 1, // Ground, Physical
    [MOVE_DUAL_WINGBEAT]     = 1, // Flying, Physical
    [MOVE_DYNAMIC_PUNCH]     = 1, // Fighting, Physical
    [MOVE_ENDURE]            = 1, // Normal, Status
    [MOVE_FIRE_FANG]         = 1, // Fire, Physical
    [MOVE_FIRE_PUNCH]        = 1, // Fire, Physical
    [MOVE_FLIP_TURN]         = 1, // Water, Physical
    [MOVE_FOUL_PLAY]         = 1, // Dark, Physical
    [MOVE_FRENZY_PLANT]      = 1, // Grass, Special
    [MOVE_FURY_CUTTER]       = 1, // Bug, Physical
    [MOVE_GRASSY_GLIDE]      = 1, // Grass, Physical
    [MOVE_HEAL_BELL]         = 1, // Normal, Status
    [MOVE_HEAT_WAVE]         = 1, // Fire, Special
    [MOVE_HIGH_HORSEPOWER]   = 1, // Ground, Physical
    [MOVE_HYDRO_CANNON]      = 1, // Water, Special
    [MOVE_HYPER_VOICE]       = 1, // Normal, Special
    [MOVE_ICE_FANG]          = 1, // Ice, Physical
    [MOVE_ICE_PUNCH]         = 1, // Ice, Physical
    [MOVE_ICY_WIND]          = 1, // Ice, Special
    [MOVE_KNOCK_OFF]         = 1, // Dark, Physical
    [MOVE_MEGA_KICK]         = 1, // Normal, Physical
    [MOVE_MEGA_PUNCH]        = 1, // Normal, Physical
    [MOVE_METRONOME]         = 1, // Normal, Status
    [MOVE_MIMIC]             = 1, // Normal, Status
    [MOVE_MUD_SLAP]          = 1, // Ground, Special
    [MOVE_OUTRAGE]           = 1, // Dragon, Physical
    [MOVE_PAIN_SPLIT]        = 1, // Normal, Status
    [MOVE_RECYCLE]           = 1, // Normal, Status
    [MOVE_ROLLOUT]           = 1, // Rock, Physical
    [MOVE_SEED_BOMB]         = 1, // Grass, Physical
    [MOVE_SEISMIC_TOSS]      = 1, // Fighting, Physical
    [MOVE_SIGNAL_BEAM]       = 1, // Bug, Special
    [MOVE_SNORE]             = 1, // Normal, Special
    [MOVE_SOFT_BOILED]       = 1, // Normal, Status
    [MOVE_STEEL_BEAM]        = 1, // Steel, Special
    [MOVE_STOMPING_TANTRUM]  = 1, // Ground, Physical
    [MOVE_SUPERPOWER]        = 1, // Fighting, Physical
    [MOVE_SWIFT]             = 1, // Normal, Special
    [MOVE_TAILWIND]          = 1, // Flying, Status
    [MOVE_THUNDER_FANG]      = 1, // Electric, Physical
    [MOVE_THUNDER_PUNCH]     = 1, // Electric, Physical
    [MOVE_TRIPLE_AXEL]       = 1, // Ice, Physical
    [MOVE_VOLT_TACKLE]       = 1, // Electric, Physical
    [MOVE_WHIRLPOOL]         = 1, // Water, Special
};

#endif // GUARD_DATA_TUTOR_MOVE_BADGES_H
