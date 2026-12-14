#ifndef SLIPPI_CSS_MAIN_C
#define SLIPPI_CSS_MAIN_C

#include "Main.h"

#include "../../Core/Notifications/Notifications.c"
#include "Chat/Chat.c"
#include "RankInfo/RankInfo.c"
#include "SheikSelector.c"

bool IsRankedMode() {
  return stc_slippi_online_mode == 0;
}

void UpdateOnlineCSS() {
  if (!IsSlippiOnlineCSS()) return;
  // bp();

  UpdateSheikSelector();

  // Do not handle notifications or chat input if on Name Entry Screen
  if (IsOnCSSNameEntryScreen()) return;

  ListenForNotifications();
  ListenForChatInput();

  if (IsRankedMode()) {
    UpdateRankInfo();
  }
}

void InitOnlineCSS() {
  if (!IsSlippiOnlineCSS()) return;

  InitChatMessages();
  InitSheikSelector();

  // Only request rank info if this is ranked
  if (IsRankedMode()) {
    InitRankInfo();
  }
}

#endif // SLIPPI_CSS_MAIN_C
