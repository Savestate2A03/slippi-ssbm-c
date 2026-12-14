#ifndef SLIPPI_H
#define SLIPPI_H

#include <mex.h>
#include <stdbool.h>

#include "ExiSlippi.h"
#include "R13.h"

#define PACK true
#define ALIGN true

#ifdef PACK
#define packed(X) __attribute__((packed)) X
#else
#define packed(X) X
#endif

#ifndef ALIGNED
#define ALIGNED(X) __attribute__((aligned(X)))
#endif

// ###############################################################################
//  EXI COMMAND Definitions
// ###############################################################################
//  For Slippi communication
#define SLIPPI_CMD_GetFrame 0x76
#define SLIPPI_CMD_CheckForReplay 0x88
#define SLIPPI_CMD_CheckForStockSteal 0x89
#define SLIPPI_CMD_SendOnlineFrame 0xB0
#define SLIPPI_CMD_CaptureSavestate 0xB1
#define SLIPPI_CMD_LoadSavestate 0xB2
#define SLIPPI_CMD_GetMatchState 0xB3
#define SLIPPI_CMD_FindOpponent 0xB4
#define SLIPPI_CMD_SetMatchSelections 0xB5
#define SLIPPI_CMD_OpenLogIn 0xB6
#define SLIPPI_CMD_LogOut 0xB7
#define SLIPPI_CMD_UpdateApp 0xB8
#define SLIPPI_CMD_GetOnlineStatus 0xB9
#define SLIPPI_CMD_CleanupConnections 0xBA
#define SLIPPI_CMD_SendChatMessage 0xBB
#define SLIPPI_CMD_GetNewSeed 0xBC
#define SLIPPI_CMD_ReportMatch 0xBD
#define SLIPPI_CMD_SendNameEntryIndex 0xBE
#define SLIPPI_CMD_NameEntryAutoComplete 0xBF
#define SLIPPI_CMD_GetRankInfo 0xE3
#define SLIPPI_CMD_FetchRankInfo 0xE4
// For Slippi file loads
#define SLIPPI_CMD_FileLength 0xD1
#define SLIPPI_CMD_FileLoad 0xD2
#define SLIPPI_CMD_GctLength 0xD3
#define SLIPPI_CMD_GctLoad 0xD4
// Misc
#define SLIPPI_CMD_GetDelay 0xD5
// For Slippi Premade Texts
#define SLIPPI_CMD_GetPremadeTextLength 0xE1
#define SLIPPI_CMD_GetPremadeText 0xE2

// ################################################################################
// # Matchmaking States
// ################################################################################
typedef enum MatchmakingConnectionState {
  MM_STATE_IDLE,
  MM_STATE_INITIALIZING,
  MM_STATE_MATCHMAKING,
  MM_STATE_OPPONENT_CONNECTING,
  MM_STATE_CONNECTION_SUCCESS,
  MM_STATE_ERROR_ENCOUNTERED
} MatchmakingConnectionState;

// ################################################################################
// # Match State Response Buffer
// ################################################################################

#pragma pack(1)

typedef struct SlippiCSSDataTable {
  ExiSlippi_MatchState_Response* msrb;
  struct SlpCSSDesc* SlpCSSDatAddress;
  Text* textStructAddress;
  u8 spinner1;
  u8 spinner2;
  u8 spinner3;
  u16 frameCounter;
  bool prevLockInState;
  u8 prevConnectedState;
  u8 zButtonHoldTimer;
  bool chatWindowOpened;
  u16 chatLastInput;
  u8 chatMsgCount;
  u8 chatLocalMsgCount;
  u8 lastChatMsgIndex;
  u8 teamIndex;
  u8 teamCostumeIndex;
} SlippiCSSDataTable;

#pragma pack()

typedef struct SlippiCSSDataTableRef {
  SlippiCSSDataTable* dt;
} SlippiCSSDataTableRef;

/** DAT Descriptors **/
typedef struct ChatWindowDesc {
  JOBJDesc* jobj;
} ChatWindowDesc;

typedef struct SlpCSSDesc {
  ChatWindowDesc* chatWindow;
  JOBJSet* chatMessage;
  MatAnimJointDesc* mode;  // This is not a desc but the struct is identical
  JOBJ* connectHelp;
  JOBJSet* rankIcons;
  JOBJDesc* sheikSelector;
} SlpCSSDesc;

Text* CreateSlippiPremadeText(int playerIndex, int messageId, int gx_link, float x, float y, float z, float scale);
int CreateSubtext(Text* text, const GXColor* color, bool includeOutline, const GXColor* outlineColor, const char* format, float scale, float x, float y, float outlineSize);
SlippiCSSDataTable* GetSlpCSSDT(void);
ExiSlippi_MatchState_Response* MSRB(void);
int GetRemotePlayerCount(void);
bool IsSlippiOnlineCSS(void);
bool IsOnCSSNameEntryScreen(void);
bool isConnected(void);
bool isWidescreen(void);

#endif  // SLIPPI_H
