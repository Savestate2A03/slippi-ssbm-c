#ifndef SLIPPI_CSS_SETUP_C
#define SLIPPI_CSS_SETUP_C

#include "../../Common.c"
#include "../../Slippi.c"
#include "../../Game/SysText.c"
#include "../../Core/Notifications/Chat/Text.c"
#include "../../Core/Notifications/Chat/ChatNotifications.c"
#include "../../Core/Notifications/Notifications.c"
#include "Chat/Chat.c"
#include "RankInfo/RankInfo.c"
#include "SheikSelector.c"
#include "Main.c"

// MexTK resolves these by name from mnFunction.txt
void minor_think(void);
void minor_load(void *data);
void minor_exit(void *data);

void minor_think(void) {
    CSS_Think();
    UpdateOnlineCSS();
}

void minor_load(void *data) {
    CSS_Load(data);
    InitOnlineCSS();
}

void minor_exit(void *data) {
    CSS_Exit(data);
}

#endif // SLIPPI_CSS_SETUP_C
