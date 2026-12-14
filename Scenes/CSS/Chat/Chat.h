#ifndef SLIPPI_CSS_CHAT_H
#define SLIPPI_CSS_CHAT_H

#include "../../../Core/Notifications/Chat/Text.h"
#include "../../../ExiSlippi.h"

#pragma pack(1)

typedef struct OutgoingChatMessageBuffer {
    u8 cmd;            // SLIPPI EXI COMMAND
    u8 messageId;    // 0xYZ (Y = group id, Z=message id)
} OutgoingChatMessageBuffer;

#pragma pack()

typedef struct ChatWindowData {
    Text *text;            // Text Struct to show headers and labels
    SlpCSSDesc *slpCss; // Slp CSS to pass around
    int groupId;        // Chat Group ID (Misc, Compliments), this holds the input value
    int framesLeft;        // FramesLeft before closing the window for inactivity
    int delayedFrames;  // Frames Counter used to allow sending another chat command
} ChatWindowData;

extern ExiSlippi_GetPlayerSettings_Response *playerSettingsResp; // Player settings

typedef struct ChatInput {
    int playerIndex;
    int input;
} ChatInput;

void InitChatMessages(void);
void ListenForChatInput(void);

#endif // SLIPPI_CSS_CHAT_H
