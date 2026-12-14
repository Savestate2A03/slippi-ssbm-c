#ifndef SLIPPI_CSS_RANK_INFO_C
#define SLIPPI_CSS_RANK_INFO_C

#include "RankInfo.h"

#include "../../../Files.h"
#include "../../../Game/Sounds.h"
#include "../../../Slippi.h"

enum LastExecutedStatus {
  LAST_EXECUTED_STATUS_NONE,
  LAST_EXECUTED_STATUS_FETCHING,
  LAST_EXECUTED_STATUS_FETCHED,
  LAST_EXECUTED_STATUS_ERROR
};

typedef struct {
  int loader;
  int ratingChange;
  int rank;
  int rating;
} RankSubtextIDs;

typedef struct {
  SlippiRank current;
  SlippiRank previous;
} RankTransition;

// Forward-declared local functions
static void InitRankIcon(SlpCSSDesc* slpCss, SlippiRank rank);
static void InitRankInfoText(SlippiRank rank, float rating, uint matches_played, RankInfo_FetchStatus status);
static void UpdateRankChangeAnim(void);
static void UpdateRatingChange(RankTransition ranks);

/* static const variables */
static const float LOW_RATING_THRESHOLD = 10.f;
static const float MED_RATING_THRESHOLD = 20.f;
static const u8 PLACEMENT_THRESHOLD = 5;
static const int RATING_CHANGE_LEN = 140;
static const int RANK_CHANGE_LEN = 10;
static const int RATING_NOTIFICATION_LEN = 200;

static const char* RANK_STRINGS[] = {
    "PENDING",
    "BRONZE 1",
    "BRONZE 2",
    "BRONZE 3",
    "SILVER 1",
    "SILVER 2",
    "SILVER 3",
    "GOLD 1",
    "GOLD 2",
    "GOLD 3",
    "PLATINUM 1",
    "PLATINUM 2",
    "PLATINUM 3",
    "DIAMOND 1",
    "DIAMOND 2",
    "DIAMOND 3",
    "MASTER 1",
    "MASTER 2",
    "MASTER 3",
    "GRANDMASTER",
};
_Static_assert(sizeof(RANK_STRINGS) / sizeof(RANK_STRINGS[0]) == RANK_COUNT, "Missing rank label");

// note: the strings themselves are mutable despite the pointer
//       array itself being immutable. this is due to the same
//       reason as to why QUESTION_MARKS isn't static const (see below)
static char* const WAITING_DOTS[] = { ".", "..", "..." }; 

/* static variables */
static ExiSlippi_GetRank_Response* rankInfoResp;
static JOBJ* rankIconJobj;
static Text* rankText;
static RankSubtextIDs rankSubtexts;
static int lastRatingTextLen;  // Used to offset the loader
static bool allowRankChanges;
static enum LastExecutedStatus lastExecutedStatus;
static uint ratingUpdateTimer;
static uint ratingChangeLen;  // Rating change sequence length
static uint loaderCount;
static uint loadTimer;

// this would normally be static const but Text_SetText's function signature for
// some reason doesn't have a const qualifier for the string that's passed in
static char QUESTION_MARKS[] = "\x81\x48\x81\x48\x81\x48\x81\x48";  // "????"

static char TEXT_BUFFERS[2][24] = {0}; // reusable text buffers for strings
#define BUFFER     (TEXT_BUFFERS[0])
#define BUFFER_ALT (TEXT_BUFFERS[1])

/**
 * GXColor color array
 *
 * Use the enum definitions provided by GXColors
 * (see: RankInfo.h) to access these by name.
 */
static GXColor COLORS[GXCOLOR_MAX] = {
    {0xff, 0xff, 0xff, 0xff},  // 0: GXCOLOR_WHITE
    {0x8e, 0x91, 0x96, 0xff},  // 1: GXCOLOR_GRAY
    {0xff, 0x00, 0x00, 0xff},  // 2: GXCOLOR_RED
    {0xff, 0xc8, 0x00, 0xff},  // 3: GXCOLOR_YELLOW
    {0x03, 0xfc, 0x1c, 0xff},  // 4: GXCOLOR_GREEN
    {0xaa, 0xad, 0xb2, 0xff}   // 5: GXCOLOR_LIGHT_GRAY
};  // Size: 6 (GXCOLOR_MAX)

static bool IsRankedMode(void) {
  return stc_slippi_online_mode == 0;
}

static RankTransition GetDisplayRanks(const ExiSlippi_GetRank_Response* resp) {
  const int current = resp->rank;
  if (current < 0 || current >= RANK_COUNT) {
    return (RankTransition){RANK_UNRANKED, RANK_UNRANKED};
  }

  const int previous = current - resp->rankChange;
  const SlippiRank rank = (SlippiRank)current;
  return (RankTransition){
      .current = rank,
      .previous = previous >= 0 && previous < RANK_COUNT ? (SlippiRank)previous : rank,
  };
}

static void GetRankInfo(ExiSlippi_GetRank_Response* resp) {
  // Get cached rank info from rust
  ExiSlippi_GetRank_Query* q = calloc(sizeof(ExiSlippi_GetRank_Query));
  q->command = ExiSlippi_Command_GET_RANK;
  ExiSlippi_Transfer(q, sizeof(ExiSlippi_GetRank_Query), ExiSlippi_TransferMode_WRITE);
  ExiSlippi_Transfer(resp, sizeof(ExiSlippi_GetRank_Response), ExiSlippi_TransferMode_READ);
  HSD_Free(q);
}

static void FetchRankInfo(void) {
  // OSReport("Fetching rank info...\n");
  // Send dolphin command to pull rank data
  ExiSlippi_FetchRank_Query* q = calloc(sizeof(ExiSlippi_FetchRank_Query));
  q->command = ExiSlippi_Command_FETCH_RANK;
  ExiSlippi_Transfer(q, sizeof(ExiSlippi_FetchRank_Query), ExiSlippi_TransferMode_WRITE);
  HSD_Free(q);
}

void InitRankInfo(void) {
  // Clear the previous scene's state before checking the new mode and visibility.
  rankInfoResp = NULL;
  rankIconJobj = NULL;
  rankText = NULL;
  rankSubtexts = (RankSubtextIDs){0};
  lastRatingTextLen = 0;
  allowRankChanges = false;
  lastExecutedStatus = LAST_EXECUTED_STATUS_NONE;
  ratingUpdateTimer = 0;
  ratingChangeLen = 0;
  loaderCount = 0;
  loadTimer = 0;

  if (!IsRankedMode()) return;

  rankInfoResp = calloc(sizeof(*rankInfoResp));
  if (!rankInfoResp) return;

  const bool isMenuTransition = stc_css_scene_info.minor_prev == 0;

  // Get rank info before fetching, this is the previous game's state
  GetRankInfo(rankInfoResp);

  bool localRankVisible = rankInfoResp->visibility & (1 << VISIBILITY_LOCAL);
  if (!localRankVisible) {
    // OSReport("rank info disabled %d\n", rankInfoResp->visibility);
    return;
  }

  // Send dolphin command to pull rank data. Only request a fetch when we transition from in-game / game setup.
  // Previous minor version will be 0 only when transitioning from the menus, I think.
  if (!isMenuTransition) {
    FetchRankInfo();
  }

  SlippiCSSDataTable* dt = GetSlpCSSDT();

  // If we are coming from CSS, always show current rank with no animations.
  // We will also allow the rank to change if when we load the CSS initially we are currently fetching or in error
  allowRankChanges = !isMenuTransition || rankInfoResp->status != RankInfo_FetchStatus_FETCHED;

  // If we are coming from in-game, we should show the current rank in the data at the start because we haven't
  // loaded the new rank data yet. We only show prev rank at the start once we've loaded the new data.
  const SlippiRank rank = GetDisplayRanks(rankInfoResp).current;
  
  InitRankIcon(dt->SlpCSSDatAddress, rank);
  InitRankInfoText(
      rank,
      rankInfoResp->ratingOrdinal,
      rankInfoResp->ratingUpdateCount,
      rankInfoResp->status);
}

static void SetRankIcon(SlippiRank rank) {
  if (rankIconJobj) {
    // Set rank icon
    JOBJ_ForEachAnim(rankIconJobj, 6, 0x400, AOBJ_ReqAnim, 1, (float)rank);  // HSD_TypeMask::TOBJ 0x400
    JOBJ_AnimAll(rankIconJobj);
    JOBJ_ForEachAnim(rankIconJobj, 6, 0x400, AOBJ_StopAnim, 6, 0, 0);
  }
}

static void SetRankText(SlippiRank rank, float rating, uint matches_played, RankInfo_FetchStatus status) {
  Text_SetText(rankText, rankSubtexts.rank, "%s", RANK_STRINGS[rank]);
  Text_SetColor(rankText, rankSubtexts.rank, &COLORS[GXCOLOR_WHITE]);

  // OSReport("Rank / rating text being set. Status: %d\n", status);

  // If fetching and we have no rank yet, show question marks
  // This will show them both while we are in pending or if a fetch failed. That's fine
  bool isFetching = status == RankInfo_FetchStatus_FETCHING;
  if (isFetching && rank == RANK_UNRANKED) {
    // Gray out rating text if elo is pending
    Text_SetText(rankText, rankSubtexts.rating, QUESTION_MARKS);  // Show question mark if match data is unreported
    Text_SetColor(rankText, rankSubtexts.rating, &COLORS[GXCOLOR_GRAY]);

    // Indicate the string is longer because the question marks are wide
    lastRatingTextLen = 6;
    return;
  }

  // Check if the user has completed their placement matches
  bool isPlaced = matches_played >= PLACEMENT_THRESHOLD;
  // Check if the user has completed their placement matches
  if (isPlaced) {
    // Show rating if placed
    sprintf(BUFFER, "%0.1f", rating);
  } else {
    // Show remaining number of sets if not placed
    sprintf(BUFFER, "%d SETS REQUIRED", 5 - matches_played);
  }

  Text_SetText(rankText, rankSubtexts.rating, BUFFER);
  Text_SetColor(rankText, rankSubtexts.rating, &COLORS[GXCOLOR_LIGHT_GRAY]);

  lastRatingTextLen = strlen(BUFFER);
}

static void InitRankIcon(SlpCSSDesc* slpCss, SlippiRank rank) {
  GOBJ* gobj = GObj_Create(0x4, 0x5, 0x80);
  rankIconJobj = JOBJ_LoadJoint(slpCss->rankIcons->jobj);

  rankIconJobj->trans.X = -9.f;
  rankIconJobj->trans.Y = -12.5f;
  rankIconJobj->scale.X = 2.f;
  rankIconJobj->scale.Y = 2.f;
  JOBJ_SetMtxDirtySub(rankIconJobj);

  // Get all animations
  JOBJ_AddSetAnim(rankIconJobj, slpCss->rankIcons, 0);
  JOBJ_ReqAnimAll(rankIconJobj, 0.0);

  SetRankIcon(rank);

  // Initialize bob animation
  JOBJ_ForEachAnim(rankIconJobj, 6, 0x20, AOBJ_ReqAnim, 1, 0.f);  // HSD_TypeMask::JOBJ 0x20
  JOBJ_AnimAll(rankIconJobj);
  JOBJ_ForEachAnim(rankIconJobj, 6, 0x20, AOBJ_StopAnim, 6, 0, 0);

  GObj_AddObject(gobj, 0x4, rankIconJobj);
  GObj_AddGXLink(gobj, GXLink_Common, 1, 129);
}

static void InitRankInfoText(SlippiRank rank, float rating, uint matches_played, RankInfo_FetchStatus status) {
  // Create text object for rank info
  rankText = Text_CreateText(0, 0);
  rankText->kerning = 1;
  rankText->align = 0;
  rankText->use_aspect = 1;
  rankText->scale = (Vec2){0.01, 0.01};
  rankText->aspect.X *= 2.5;

  // Create rank label text
  const int rankLabelSubtextId = Text_AddSubtext(rankText, -1110, 850, "Rank");
  Text_SetScale(rankText, rankLabelSubtextId, 4, 4);
  Text_SetColor(rankText, rankLabelSubtextId, &COLORS[GXCOLOR_GRAY]);

  // Create rank text
  rankSubtexts.rank = Text_AddSubtext(rankText, -640, 1100, "");
  Text_SetScale(rankText, rankSubtexts.rank, 4, 4);
  // Create rating text
  rankSubtexts.rating = Text_AddSubtext(rankText, -640, 1250, "");
  Text_SetScale(rankText, rankSubtexts.rating, 3.5, 3.5);
  // Set text
  SetRankText(rank, rating, matches_played, status);

  // Initialize rank loader
  rankSubtexts.loader = Text_AddSubtext(rankText, -640, 1224, "");
  Text_SetScale(rankText, rankSubtexts.loader, 4.25, 4.25);
  Text_SetColor(rankText, rankSubtexts.loader, &COLORS[GXCOLOR_YELLOW]);
}

void UpdateRankInfo(void) {
  if (!allowRankChanges || !IsRankedMode() || !(rankInfoResp->visibility & (1 << VISIBILITY_LOCAL))) {
    return;
  }

  // Make sure the rank info is up to date
  GetRankInfo(rankInfoResp);

  const RankInfo_FetchStatus responseStatus = rankInfoResp->status;
  const RankTransition ranks = GetDisplayRanks(rankInfoResp);

  if (responseStatus == RankInfo_FetchStatus_FETCHED) {
    bool isPlaced = rankInfoResp->ratingUpdateCount >= PLACEMENT_THRESHOLD;

    // Only initialize the fetched status if we didn't previously process a fetched response status
    if (lastExecutedStatus != LAST_EXECUTED_STATUS_FETCHED) {
      // Determine the duration of the rating increase / decrease
      const float change = fabs(rankInfoResp->ratingChange);
      if (change < LOW_RATING_THRESHOLD) {
        ratingChangeLen = RATING_CHANGE_LEN * 0.25f;
      } else if (change < MED_RATING_THRESHOLD) {
        ratingChangeLen = RATING_CHANGE_LEN * 0.5f;
      } else {
        ratingChangeLen = RATING_CHANGE_LEN;
      }

      // Here we load the "previous" values because we are about to transition from those to the current.
      uint matchesPlayed = rankInfoResp->ratingUpdateCount;
      float prevRating = rankInfoResp->ratingOrdinal - rankInfoResp->ratingChange;
      SetRankIcon(ranks.previous);
      SetRankText(ranks.previous, prevRating, matchesPlayed, responseStatus);

      // Clear loader
      Text_SetText(rankText, rankSubtexts.loader, "");
    } else if (isPlaced) {
      UpdateRatingChange(ranks);
      if (ranks.current != ranks.previous) {
        UpdateRankChangeAnim();
      }
    }

    // Allow other states to be initialized again
    lastExecutedStatus = LAST_EXECUTED_STATUS_FETCHED;
  } else if (responseStatus == RankInfo_FetchStatus_ERROR) {
    // Initialize error state
    if (lastExecutedStatus != LAST_EXECUTED_STATUS_ERROR) {
      // Clear loader
      Text_SetText(rankText, rankSubtexts.loader, "");

      sprintf(BUFFER, "Error");
      sprintf(BUFFER_ALT, "Failed to get rank");

      Text_SetText(rankText, rankSubtexts.rank, BUFFER);
      Text_SetColor(rankText, rankSubtexts.rank, &COLORS[GXCOLOR_WHITE]);

      Text_SetText(rankText, rankSubtexts.rating, BUFFER_ALT);
      Text_SetColor(rankText, rankSubtexts.rating, &COLORS[GXCOLOR_RED]);
    }

    // Prevent error logic from looping, allow rank initialization again
    lastExecutedStatus = LAST_EXECUTED_STATUS_ERROR;
  } else if (responseStatus == RankInfo_FetchStatus_FETCHING) {
    // Initialize fetching state
    if (lastExecutedStatus != LAST_EXECUTED_STATUS_FETCHING) {
      // Set the rank icon and text values based on what data we previously had. That means loading
      // the "current" values because we haven't loaded the new stuff yet.
      uint matchesPlayed = rankInfoResp->ratingUpdateCount;
      SetRankIcon(ranks.current);
      SetRankText(ranks.current, rankInfoResp->ratingOrdinal, matchesPlayed, responseStatus);

      // Set loader position
      float loaderPosX = -640.f + (lastRatingTextLen * 60.f);
      Text_SetPosition(rankText, rankSubtexts.loader, loaderPosX, 1224);
    }

    // Update unreported loader
    if (loadTimer % 15 == 0) {
      Text_SetText(rankText, rankSubtexts.loader, WAITING_DOTS[loaderCount]);
      loaderCount++;
      loaderCount = loaderCount % 3;
    }

    loadTimer++;

    // Reset rank initialization and error shown flags
    lastExecutedStatus = LAST_EXECUTED_STATUS_FETCHING;
  }
}

static float InterpRating(float ratingOrdinal, float ratingChange) {
  // Percent completion of rating increment
  float completion = ratingUpdateTimer / (float)ratingChangeLen;
  return (ratingOrdinal - ratingChange) + (ratingChange * completion);
}

static int GetRatingChangeSFX(float ratingChange /* unused */) {
  if (rankInfoResp->ratingChange > 0) {
    return TICK_UP;
  }
  if (rankInfoResp->ratingChange < 0) {
    return TICK_DOWN;
  } else {
    return 0xD0;
  }
}

static int GetRankChangeSFX(RankTransition ranks) {
  if (ranks.current > ranks.previous) {
    return RANK_UP_SMALL;
  } else if (ranks.current < ranks.previous) {
    return RANK_DOWN_SMALL;
  } else {
    return 0xD0;
  }
}

static void UpdateRankChangeAnim(void) {
  if (ratingUpdateTimer >= ratingChangeLen) {
    const int rankAnimFrame = ratingUpdateTimer - ratingChangeLen;
    if (rankAnimFrame > 0 && rankAnimFrame < RANK_CHANGE_LEN) {
      JOBJ_ForEachAnim(rankIconJobj, 6, 0x20, AOBJ_ReqAnim, 1, (float)rankAnimFrame);  // HSD_TypeMask::JOBJ 0x20
      JOBJ_AnimAll(rankIconJobj);
    }
  }
}

static void UpdateRatingChange(RankTransition ranks) {
  // Increment rating ordinal text
  if (ratingUpdateTimer % 2 == 1 && ratingUpdateTimer < ratingChangeLen) {
    // Calculate rating increment for counting effect
    float displayRating = InterpRating(
        rankInfoResp->ratingOrdinal,
        rankInfoResp->ratingChange);

    sprintf(BUFFER, "%0.1f", displayRating);
    Text_SetText(rankText, rankSubtexts.rating, BUFFER);

    u8 tickVolume = 0;
    if (rankInfoResp->ratingChange > 0) {
      tickVolume = TICK_UP_VOL;
    }
    if (rankInfoResp->ratingChange < 0) {
      tickVolume = TICK_DOWN_VOL;
    }

    // Play tick sound effect during rating change
    SFX_PlayRaw(GetRatingChangeSFX(rankInfoResp->ratingChange), tickVolume, 64, 0, 0);
  } else if (ratingUpdateTimer == ratingChangeLen) {
    // Set rating text to exact amount to prevent interp inaccuracies
    sprintf(BUFFER, "%0.1f", rankInfoResp->ratingOrdinal);
    Text_SetText(rankText, rankSubtexts.rating, BUFFER);
  }

  if (ratingUpdateTimer == ratingChangeLen + RANK_CHANGE_LEN) {
    // Play sound for rank up / down
    SFX_PlayRaw(GetRankChangeSFX(ranks), 255, 64, 0, 0);
  }

  if (ratingUpdateTimer < ratingChangeLen + RANK_CHANGE_LEN + RATING_NOTIFICATION_LEN) {
    if (ratingUpdateTimer == ratingChangeLen + (int)(RANK_CHANGE_LEN / 2) + 1) {
      // Handle rank-up SFX and show rating change notification
      if (rankInfoResp->ratingChange != 0) {
        sprintf(BUFFER, "%s%0.1f", (rankInfoResp->ratingChange > 0 ? "\x81\x7B" : "\x81\x7C"), fabs(rankInfoResp->ratingChange));

        // Create subtext for rating change
        rankSubtexts.ratingChange = Text_AddSubtext(rankText, -225, 1260, BUFFER);
        Text_SetScale(rankText, rankSubtexts.ratingChange, 3.0, 3.0);

        // Determine text color
        if (rankInfoResp->ratingChange > 0) {
          Text_SetColor(rankText, rankSubtexts.ratingChange, &COLORS[GXCOLOR_GREEN]);
          // Play sfx for end of counting
          SFX_PlayRaw(RATING_INCREASE, 255, 64, 0, 0);
        }
        if (rankInfoResp->ratingChange < 0) {
          Text_SetColor(rankText, rankSubtexts.ratingChange, &COLORS[GXCOLOR_RED]);
          // Play sfx for end of counting
          SFX_PlayRaw(RATING_DECREASE, 255, 64, 0, 0);
        }
      } else {
        // In the case where there is no rating change, assume the result did not go through
        rankSubtexts.ratingChange = Text_AddSubtext(rankText, -225, 1260, "result pending");
        Text_SetScale(rankText, rankSubtexts.ratingChange, 3.0, 3.0);
        Text_SetColor(rankText, rankSubtexts.ratingChange, &COLORS[GXCOLOR_YELLOW]);
      }

      // Set new rank icon and text
      if (ranks.current != ranks.previous) {
        // Update rank icon
        SetRankIcon(ranks.current);
        // Update rank text
        float newRating = rankInfoResp->ratingOrdinal;
        uint matchesPlayed = rankInfoResp->ratingUpdateCount;
        SetRankText(ranks.current, newRating, matchesPlayed, RankInfo_FetchStatus_FETCHED);
      }
    }

    // Clear notification string after rating change
    if (ratingUpdateTimer == ratingChangeLen + RANK_CHANGE_LEN + RATING_NOTIFICATION_LEN - 1) {
      if (rankSubtexts.ratingChange != 0) {
        Text_SetText(rankText, rankSubtexts.ratingChange, "");
      }
    }
  }
  ratingUpdateTimer++;
}

#endif  // SLIPPI_CSS_RANK_INFO_C
