#ifndef SLIPPI_CORE_CHAT_NOTIFICATION_H
#define SLIPPI_CORE_CHAT_NOTIFICATION_H

#include "../../../Slippi.h"
#include "../Notifications.h"

#define CHAT_SOUND_NEW_MESSAGE 0xb7        // Global Sound ID
#define CHAT_SOUND_BLOCK_MESSAGE 0x3    // Common Sound
#define CHAT_SOUND_OPEN_WINDOW 0x2        // Common Sound
#define CHAT_SOUND_CANCEL_MESSAGE 0x0   // Common Sound

#define CHAT_FRAMES 20                    // Frames that a chat notification message lives for
#define CHAT_MAX_PLAYER_MESSAGES 4        // Max Messagees allowed per player

enum ChatMessageGenTypes {
    CHAT_MESSAGE_GEN_TYPE_SUBTEXT,
    CHAT_MESSAGE_GEN_TYPE_SYSTEXT,
    CHAT_MESSAGE_GEN_TYPE_EXI,
};

enum ChatMessageSpecialIDs{
    CHAT_MESSAGE_ID_DISABLED = 0x10,
};

#ifndef CHAT_MESSAGE_GEN_TYPE
#define CHAT_MESSAGE_GEN_TYPE CHAT_MESSAGE_GEN_TYPE_SYSTEXT
#endif

void ListenForChatNotifications(void);
void CreateAndAddChatMessage(SlpCSSDesc *slpCss, ExiSlippi_MatchState_Response *msrb, int playerIndex, int messageId);
bool CanAddNewChatMessage(void);

#endif // SLIPPI_CORE_CHAT_NOTIFICATION_H