#ifndef SLIPPI_CSS_MAIN_C
#define SLIPPI_CSS_MAIN_C

#include "Main.h"

#include "../../Slippi.h"
#include "../../Core/Notifications/Notifications.h"
#include "Chat/Chat.h"
#include "RankInfo/RankInfo.h"
#include "SheikSelector.h"

void UpdateOnlineCSS(void) {
  if (!IsSlippiOnlineCSS()) return;
  // bp();

  UpdateSheikSelector();

  // Do not handle notifications or chat input if on Name Entry Screen
  if (IsOnCSSNameEntryScreen()) return;

  ListenForNotifications();
  ListenForChatInput();

  UpdateRankInfo();
}

void InitOnlineCSS(void) {
  if (!IsSlippiOnlineCSS()) return;

  InitChatMessages();
  InitSheikSelector();
  InitRankInfo();
}

#endif // SLIPPI_CSS_MAIN_C
