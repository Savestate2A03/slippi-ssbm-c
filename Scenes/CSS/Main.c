#ifndef SLIPPI_CSS_MAIN_C
#define SLIPPI_CSS_MAIN_C

#include "Main.h"

#include "../../Slippi.h"
#include "../../Core/Notifications/Notifications.h"
#include "Chat/Chat.h"
#include "RankInfo/RankInfo.h"
#include "SheikSelector.h"

static bool IsRankedMode(void) {
  return stc_slippi_online_mode == 0;
}

void UpdateOnlineCSS(void) {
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

void InitOnlineCSS(void) {
  if (!IsSlippiOnlineCSS()) return;

  InitChatMessages();
  InitSheikSelector();

  // Only request rank info if this is ranked
  if (IsRankedMode()) {
    InitRankInfo();
  }
}

#endif // SLIPPI_CSS_MAIN_C
