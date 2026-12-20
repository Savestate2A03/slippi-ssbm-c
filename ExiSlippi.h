#ifndef EXI_SLIPPI_H
#define EXI_SLIPPI_H

#include <mex.h>

typedef enum ExiSlippi_Command {
  ExiSlippi_Command_SET_MATCH_SELECTIONS = 0xb5,
  ExiSlippi_Command_CLEANUP_CONNECTION   = 0xba,
  ExiSlippi_Command_OVERWRITE_SELECTIONS = 0xbf,
  ExiSlippi_Command_GP_COMPLETE_STEP     = 0xc0,
  ExiSlippi_Command_GP_FETCH_STEP        = 0xc1,
  ExiSlippi_Command_REPORT_SET_COMPLETE  = 0xc2,
  ExiSlippi_Command_GET_PLAYER_SETTINGS  = 0xc3,
  ExiSlippi_Command_REPORT_MATCH_STATUS  = 0xc4,
  ExiSlippi_Command_GET_RANK             = 0xe3,
  ExiSlippi_Command_FETCH_RANK           = 0xe4
} ExiSlippi_Command;

typedef enum ExiSlippi_TransferMode {
  ExiSlippi_TransferMode_READ  = 0,
  ExiSlippi_TransferMode_WRITE = 1
} ExiSlippi_TransferMode;

typedef enum ExiSlippi_SelectionOption {
  ExiSlippi_SelectionOption_UNSET,
  ExiSlippi_SelectionOption_MERGE,
  ExiSlippi_SelectionOption_CLEAR, // Unsupported
  ExiSlippi_SelectionOption_RANDOM // Supported for stage only
} ExiSlippi_SelectionOption;

typedef enum ExiSlippi_MmState {
  ExiSlippi_MmState_UNSET,
  ExiSlippi_MmState_INITIALIZING,
  ExiSlippi_MmState_MATCHMAKING,
  ExiSlippi_MmState_OPPONENT_CONNECTING,
  ExiSlippi_MmState_CONNECTION_SUCCESS,
  ExiSlippi_MmState_ERROR_ENCOUNTERED
} ExiSlippi_MmState;

// Using pragma pack here will remove any structure padding which is what EXI comms expect
// https://www.geeksforgeeks.org/how-to-avoid-structure-padding-in-c/
#pragma pack(1)

typedef struct ExiSlippi_SetSelections_Query {
  u8 command;
  u8 team_id;
  u8 char_id;
  u8 char_color_id;
  u8 char_option;
  u16 stage_id;
  u8 stage_option;
  u8 online_mode;
} ExiSlippi_SetSelections_Query;

typedef struct ExiSlippi_OverwriteCharSelections {
  u8 is_set;
  u8 char_id;
  u8 char_color_id;
} ExiSlippi_OverwriteCharSelections;
typedef struct ExiSlippi_OverwriteSelections_Query {
  u8 command;
  u16 stage_id;
  ExiSlippi_OverwriteCharSelections chars[4];
} ExiSlippi_OverwriteSelections_Query;

typedef struct ExiSlippi_CompleteStep_Query {
  u8 command;
  u8 step_idx;
  u8 char_selection;
  u8 char_color_selection;
  u8 stage_selections[2];
} ExiSlippi_CompleteStep_Query;

typedef struct ExiSlippi_FetchStep_Query {
  u8 command;
  u8 step_idx;
} ExiSlippi_FetchStep_Query;

typedef struct ExiSlippi_FetchStep_Response {
  u8 is_found;
  u8 is_skip;
  u8 char_selection;
  u8 char_color_selection;
  u8 stage_selections[2];
} ExiSlippi_FetchStep_Response;

#define EXI_PLAYER_NAME_SIZE 31
#define EXI_CONNECT_CODE_SIZE 10

typedef struct ExiSlippi_MatchState_Response {
  u8 mm_state;
  u8 is_local_player_ready;
  u8 is_remote_player_ready;
  u8 local_player_idx;
  u8 remote_player_idx;
  u32 rng_offset;
  u8 delay_frames;
  u8 usr_chat_msg_id;
  u8 opp_chat_msg_id;
  u8 chat_msg_player_idx;
  s8 p1_rank;
  s8 p2_rank;
  char local_name[EXI_PLAYER_NAME_SIZE];
  char p1_name[EXI_PLAYER_NAME_SIZE];
  char p2_name[EXI_PLAYER_NAME_SIZE];
  char p3_name[EXI_PLAYER_NAME_SIZE];
  char p4_name[EXI_PLAYER_NAME_SIZE];
  char opp_name[EXI_PLAYER_NAME_SIZE];
  char p1_connect_code[EXI_CONNECT_CODE_SIZE];
  char p2_connect_code[EXI_CONNECT_CODE_SIZE];
  char p3_connect_code[EXI_CONNECT_CODE_SIZE];
  char p4_connect_code[EXI_CONNECT_CODE_SIZE];
  char p1_uid[29];
  char p2_uid[29];
  char p3_uid[29];
  char p4_uid[29];
  char err_msg[241];
  u8 game_info_block[0x138];
  char matchmake_id[51];
} ExiSlippi_MatchState_Response;

typedef struct ExiSlippi_CleanupConnection_Query {
  u8 command;
} ExiSlippi_CleanupConnection_Query;

typedef struct ExiSlippi_ReportCompletion_Query {
  u8 command;
  u8 end_mode;
} ExiSlippi_ReportCompletion_Query;

typedef struct ExiSlippi_ReportMatchStatus_Query {
  u8 command;
  u8 statusIdx; // Maps to a string on Dolphin side
} ExiSlippi_ReportMatchStatus_Query;

typedef struct ExiSlippi_GetPlayerSettings_Query {
  u8 command;
} ExiSlippi_GetPlayerSettings_Query;

#define EXI_CHAT_MESSAGE_SIZE 51

typedef struct PlayerSettings {
  char chatMessages[16][EXI_CHAT_MESSAGE_SIZE];
} PlayerSettings;

typedef struct ExiSlippi_GetPlayerSettings_Response {
  PlayerSettings settings[4];
} ExiSlippi_GetPlayerSettings_Response;

typedef enum RankInfo_FetchStatus {
  RankInfo_FetchStatus_FETCHING = 0,
  RankInfo_FetchStatus_FETCHED  = 1,
  RankInfo_FetchStatus_ERROR    = 2
} RankInfo_FetchStatus;

typedef struct ExiSlippi_FetchRank_Query {
  u8 command;
} ExiSlippi_FetchRank_Query;

typedef struct ExiSlippi_GetRank_Query {
  u8 command;
} ExiSlippi_GetRank_Query;

typedef struct ExiSlippi_GetRank_Response {
  u8 visibility;
  u8 status;
  s8 rank;
  float ratingOrdinal;
  u32 ratingUpdateCount;
  float ratingChange;
  s8 rankChange;
} ExiSlippi_GetRank_Response;

// Not sure if resetting is strictly needed, might be contained to the file
#pragma pack()

#define EXI_TRANSFER_ALIGNMENT 32

void ExiSlippi_Transfer(void* msg, u32 length, u8 mode);
ExiSlippi_MatchState_Response* ExiSlippi_LoadMatchState(ExiSlippi_MatchState_Response* msrb);

#endif
