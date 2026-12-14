#ifndef SLIPPI_CSS_RANK_INFO_H
#define SLIPPI_CSS_RANK_INFO_H

#include "../../../Common.h"
#include "../../../ExiSlippi.h"

// ENUMS
typedef enum SlippiRank : u8 {
  RANK_UNRANKED = 0,
  RANK_BRONZE_1,
  RANK_BRONZE_2,
  RANK_BRONZE_3,
  RANK_SILVER_1,
  RANK_SILVER_2,
  RANK_SILVER_3,
  RANK_GOLD_1,
  RANK_GOLD_2,
  RANK_GOLD_3,
  RANK_PLATINUM_1,
  RANK_PLATINUM_2,
  RANK_PLATINUM_3,
  RANK_DIAMOND_1,
  RANK_DIAMOND_2,
  RANK_DIAMOND_3,
  RANK_MASTER_1,
  RANK_MASTER_2,
  RANK_MASTER_3,
  RANK_GRANDMASTER,
  RANK_COUNT
} SlippiRank;

// STRUCTS
typedef struct RankInfo {
  u8 visibility;
  u8 status;
  SlippiRank rank;
  float ratingOrdinal;
  u8 global;
  u8 regional;
  u32 ratingUpdateCount;
  float ratingChange;
  s8 rankChange;
} RankInfo;

enum RankVisibility {
  VISIBILITY_LOCAL,
  VISIBILITY_OPPONENT
};

// SFX
typedef enum RankSFX : u16 {
  RANK_UP_SMALL = 0xAA,
  RANK_UP_BIG = 0xAB,
  RANK_DOWN_SMALL = 0xBE,
  RANK_DOWN_BIG = 0xBF,
  RATING_INCREASE = 0x69,
  RATING_DECREASE = 0x19E,
  TICK_UP_VOL = 150,
  TICK_DOWN_VOL = 100,
  TICK_UP = 0xBB,
  TICK_DOWN = 0xEA,
} RankSFX;

// GX COLORS
enum GXColors {
  GXCOLOR_WHITE = 0,
  GXCOLOR_GRAY,
  GXCOLOR_RED,
  GXCOLOR_YELLOW,
  GXCOLOR_GREEN,
  GXCOLOR_LIGHT_GRAY,
  GXCOLOR_MAX
};

// FUNCTIONS
void InitRankInfo(void);
void UpdateRankInfo(void);

#endif // SLIPPI_CSS_RANK_INFO_H
