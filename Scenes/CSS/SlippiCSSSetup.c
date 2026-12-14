#ifndef SLIPPI_CSS_SETUP_C
#define SLIPPI_CSS_SETUP_C

#include "../../Common.c"
#include "../../Extras.c"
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
void minor_load(void);
void minor_exit(void);

//Runs every frame during CSS
void minor_think(void) {
    void (*CSS_think)() = (void *) 0x802669F4;
    CSS_think();
    UpdateOnlineCSS();
}

//Runs when CSS is loaded
void minor_load(void) {
    void (*CSS_load)() = (void *) 0x8026688C;
    CSS_load();
    InitOnlineCSS();
    // OSReport("CSS_load\n");
}

//Runs when leaving CSS
void minor_exit(void) {
    void (*CSS_exit)() = (void *) 0x80266D70;
    CSS_exit();
    // OSReport("CSS_exit\n");
}

#endif // SLIPPI_CSS_SETUP_C
