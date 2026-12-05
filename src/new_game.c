#include "global.h"
#include "clock.h"
#include "new_game.h"
#include "static_encounters.h"
#include "random.h"
#include "clock.h"
#include "pokemon.h"
#include "roamer.h"
#include "pokemon_size_record.h"
#include "script.h"
#include "lottery_corner.h"
#include "play_time.h"
#include "mauville_old_man.h"
#include "match_call.h"
#include "lilycove_lady.h"
#include "load_save.h"
#include "pokeblock.h"
#include "dewford_trend.h"
#include "berry.h"
#include "rtc.h"
#include "easy_chat.h"
#include "event_data.h"
#include "money.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "tv.h"
#include "coins.h"
#include "text.h"
#include "overworld.h"
#include "mail.h"
#include "battle_records.h"
#include "item.h"
#include "pokedex.h"
#include "apprentice.h"
#include "frontier_util.h"
#include "pokedex.h"
#include "save.h"
#include "link_rfu.h"
#include "main.h"
#include "contest.h"
#include "item_menu.h"
#include "pokemon_storage_system.h"
#include "pokemon_jump.h"
#include "decoration_inventory.h"
#include "secret_base.h"
#include "string_util.h"
#include "player_pc.h"
#include "field_specials.h"
#include "berry_powder.h"
#include "mystery_gift.h"
#include "union_room_chat.h"
#include "constants/map_groups.h"
#include "constants/items.h"
#include "difficulty.h"
#include "follower_npc.h"
#include "new_game_options.h"
#include "new_game_plus.h"

extern const u8 EventScript_ResetAllMapFlags[];
extern const u8 EventScript_ResetAllMapFlagsFrlg[];

static void ClearFrontierRecord(void);
static void WarpToTruck(void);
static void ResetMiniGamesRecords(void);
static void ResetItemFlags(void);
static void ResetDexNav(void);
static void ResetExtraTrainerFlags(void);
static void EnableStartingFeatures(void);

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA bool8 gEnableContestDebugging = FALSE;

static const struct ContestWinner sContestWinnerPicDummy =
{
    .monName = _(""),
    .trainerName = _("")
};

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

u32 GetTrainerId(u8 *trainerId)
{
    return (trainerId[3] << 24) | (trainerId[2] << 16) | (trainerId[1] << 8) | (trainerId[0]);
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

static void InitPlayerTrainerId(void)
{
    u32 trainerId = (Random() << 16) | GetGeneratedTrainerIdLower();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
}

// L=A isnt set here for some reason.
static void SetDefaultOptions(void)
{
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_MID;
    gSaveBlock2Ptr->optionsWindowFrameType = 0;
    gSaveBlock2Ptr->optionsSound = OPTIONS_SOUND_MONO;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    gSaveBlock2Ptr->regionMapZoom = FALSE;
}

static void ClearPokedexFlags(void)
{
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
}

void ClearAllContestWinnerPics(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();

    // Clear Museum paintings
    for (i = MUSEUM_CONTEST_WINNERS_START; i < NUM_CONTEST_WINNERS; i++)
        gSaveBlock1Ptr->contestWinners[i] = sContestWinnerPicDummy;
}

static void ClearFrontierRecord(void)
{
    CpuFill32(0, &gSaveBlock2Ptr->frontier, sizeof(gSaveBlock2Ptr->frontier));

    gSaveBlock2Ptr->frontier.opponentNames[0][0] = EOS;
    gSaveBlock2Ptr->frontier.opponentNames[1][0] = EOS;
}

static void WarpToTruck(void)
{
    if (IS_FRLG)
        SetWarpDestination(MAP_GROUP(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), MAP_NUM(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), WARP_ID_NONE, 6, 6);
    else
        SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
    WarpIntoMap();
}

void Sav2_ClearSetDefault(void)
{
    ClearSav2();
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
    ResetPokeblockScrollPositions();
}

void NewGameInitData(void)
{
#if IS_FRLG
    u8 rivalName[PLAYER_NAME_LENGTH + 1];
#endif
    // NEW GAME+ (src/new_game_plus.c): decided from the loaded save before anything is reset.
    bool32 isNewGamePlus = NewGameOptions_IsNewGamePlusPending() && CanStartNewGamePlus();
    struct Pokemon leftoverParty[PARTY_SIZE];
    u32 leftoverPartyCount = 0;
    void *newGamePlusItems = NULL;

    // Move the party into the PC before it is zeroed below, and copy the non-key items aside
    // before ClearSav1/ClearSav3/ClearBag and the encryption key reset.
    if (isNewGamePlus)
    {
        leftoverPartyCount = NewGamePlus_MovePartyToPC(leftoverParty);
        newGamePlusItems = NewGamePlus_SaveItems();
    }
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
        RtcReset();

#if IS_FRLG
    StringCopy(rivalName, gSaveBlock1Ptr->rivalName);
#endif
    gDifferentSaveFile = TRUE;
    gSaveBlock2Ptr->encryptionKey = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ClearFrontierRecord();
    ClearSav1();
    ClearSav3();
    ClearAllMail();
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
    gSaveBlock2Ptr->gcnLinkFlags = 0;
    InitPlayerTrainerId();
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    SetMoney(&gSaveBlock1Ptr->money, 30000);
    SetCoins(0);
    ResetLinkContestBoolean();
    ResetGameStats();
    ClearAllContestWinnerPics();
    ClearPlayerLinkBattleRecords();
    InitSeedotSizeRecord();
    InitLotadSizeRecord();
    gPartiesCount[B_TRAINER_PLAYER] = 0;
    ZeroPlayerPartyMons();
    if (isNewGamePlus)
    {
        // Keep the PC boxes (with the party now in them), all back to level 1.
        NewGamePlus_LevelDownStorage();
        // ClearSav1 wiped Walda's wallpaper settings, which ResetPokemonStorageSystem would restore.
        ResetWaldaWallpaper();
        NewGamePlus_RestoreLeftoverParty(leftoverParty, leftoverPartyCount);
        // After ResetPokedex/ClearPokedexFlags: the kept Pokémon count as seen and caught.
        NewGamePlus_RegisterOwnedMonsInPokedex();
        // After InitEventData, which cleared every flag (and with it this one on a normal new game).
        FlagSet(FLAG_IS_NEW_GAME_PLUS);
    }
    else
    {
        ResetPokemonStorageSystem();
    }
    DeactivateAllRoamers();
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    ClearBag();
    NewGameInitPCItems();
    if (isNewGamePlus)
        NewGamePlus_RestoreItems(newGamePlusItems);
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    UpdateDailySeed();
    WarpToTruck();
    if (IS_FRLG)
        RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    else
        RunScriptImmediately(EventScript_ResetAllMapFlags);
#if IS_FRLG
        StringCopy(gSaveBlock1Ptr->rivalName, rivalName);
#endif
    ResetMiniGamesRecords();
    InitUnionRoomChatRegisteredTexts();
    InitLilycoveLady();
    ResetAllApprenticeData();
    ClearRankingHallRecords();
    InitMatchCallCounters();
    ClearMysteryGift();
    WipeTrainerNameRecords();
    ResetTrainerHillResults();
    ResetTrainerTowerResults();
    ResetContestLinkResults();
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    ResetItemFlags();
    ResetDexNav();
    ResetExtraTrainerFlags();
    ResetStaticEncounters();
    ClearFollowerNPCData();
    EnableStartingFeatures();
}

static void ResetMiniGamesRecords(void)
{
    CpuFill16(0, &gSaveBlock2Ptr->berryCrush, sizeof(struct BerryCrush));
    SetBerryPowder(&gSaveBlock2Ptr->berryCrush.berryPowderAmount, 0);
    ResetPokemonJumpRecords();
    CpuFill16(0, &gSaveBlock2Ptr->berryPick, sizeof(struct BerryPickingResults));
}

// Defeated flags of the Kanto trainers (trainer IDs above the SaveBlock1 trainer flags).
static void ResetExtraTrainerFlags(void)
{
#if EXTRA_TRAINER_FLAGS_BYTES > 0
    memset(gSaveBlock3Ptr->kantoTrainerFlags, 0, sizeof(gSaveBlock3Ptr->kantoTrainerFlags));
#endif
#if EXTRA_TRAINER_FLAGS_BYTES_2 > 0
    memset(gSaveBlock3Ptr->kantoTrainerFlags2, 0, sizeof(gSaveBlock3Ptr->kantoTrainerFlags2));
#endif
}

static void ResetItemFlags(void)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    memset(&gSaveBlock3Ptr->itemFlags, 0, sizeof(gSaveBlock3Ptr->itemFlags));
#endif
}

// Built-in features that are available from the very start (both data modes),
// as in R.O.W.E., which handed the player the DexNav in the moving truck.
static void EnableStartingFeatures(void)
{
    // Running Shoes are available from the start; Mom's Littleroot scene still plays but is now redundant.
    FlagSet(FLAG_SYS_B_DASH);
#if DEXNAV_ENABLED
    FlagSet(DN_FLAG_DEXNAV_GET);
    FlagSet(DN_FLAG_DETECTOR_MODE);
#endif
    if (P_FLAG_EGG_MOVES != 0)
        FlagSet(P_FLAG_EGG_MOVES);
    if (P_FLAG_TUTOR_MOVES != 0)
        FlagSet(P_FLAG_TUTOR_MOVES);

    // Exp. Share (Gen 6 key-item toggle) in the bag from the start, switched ON.
    // Mr. Stone (RustboroCity_DevonCorp_3F) no longer hands one out.
    AddBagItem(ITEM_EXP_SHARE, 1);
#if I_EXP_SHARE_ITEM >= GEN_6
    FlagSet(I_EXP_SHARE_FLAG);
#endif

    // Old Rod in the bag from the start. The Dewford fisherman who used to hand it out
    // now gives Lure Balls instead (still tracked by FLAG_RECEIVED_OLD_ROD).
    // Checked first so a New Game+ bag that kept its Old Rod doesn't get a second one.
    if (!CheckBagHasItem(ITEM_OLD_ROD, 1))
        AddBagItem(ITEM_OLD_ROD, 1);

    // Escape Rope in the bag from the start. With I_KEY_ESCAPE_ROPE >= GEN_8 it is a
    // reusable Key Item (not consumed on use), so one copy lasts the whole game.
    if (!CheckBagHasItem(ITEM_ESCAPE_ROPE, 1))
        AddBagItem(ITEM_ESCAPE_ROPE, 1);
}

static void ResetDexNav(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == TRUE
    memset(gSaveBlock3Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock3Ptr->dexNavSearchLevels));
#endif
    gSaveBlock3Ptr->dexNavChain = 0;
}
