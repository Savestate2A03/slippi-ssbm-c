#ifndef SLIPPI_CSS_CHAT_C
#define SLIPPI_CSS_CHAT_C

#include "Chat.h"
#include "../../../ExiSlippi.h"
#include "../../../Common.h"
#include "../../../Game/Sounds.h"

#include "../../../Core/Notifications/Chat/ChatNotifications.h"

#define CHAT_WINDOW_FRAMES 150         // 2.5 seconds at 60fps
#define CHAT_ALLOW_COMMAND_FRAMES 12   // 0.2 seconds at 60fps

static GOBJ *_chatMainGOBJ = NULL;
static GOBJ *_chatWindowGOBJ = NULL;

ExiSlippi_GetPlayerSettings_Response *playerSettingsResp = NULL;

// Forward-declared local functions
static void UpdateChat(GOBJ *gobj);
static void CreateAndOpenChatWindow(void);
static void UpdateChatWindow(GOBJ *gobj);
static void CloseChatWindow(JOBJ *jobj, ChatWindowData *data);
static int PadGetChatInput(bool checkForCommands);
static void SendOutgoingChatCommand(int messageId);

static void FreeChat(void *ptr) {
    _chatMainGOBJ = NULL;
    if (ptr) HSD_Free(ptr);
}

static void FreeChatWindow(void *ptr) {
    _chatWindowGOBJ = NULL;
    if (ptr) HSD_Free(ptr);
}

void InitChatMessages(void) {
    playerSettingsResp = calloc(sizeof(*playerSettingsResp));

    ExiSlippi_GetPlayerSettings_Query query ALIGNED(EXI_TRANSFER_ALIGNMENT) = {
        .command = ExiSlippi_Command_GET_PLAYER_SETTINGS,
    };
    ExiSlippi_Transfer(&query, sizeof(query), ExiSlippi_TransferMode_WRITE);
    ExiSlippi_Transfer(playerSettingsResp, sizeof(*playerSettingsResp), ExiSlippi_TransferMode_READ);
}

/**
 * This method handles a proc that checks for player input 
 * on the SLIPPI online CSS to:
 * 1 - Handle Chat Window
 * 2 - Send Chat Command to Dolphin
 */
void ListenForChatInput(void) {
    // OSReport("ListenForChatInput 0x%x 0x%x 0x%x 0x%x 0x%x\n",_chatMainGOBJ, _chatMainGOBJ->previous, _chatMainGOBJ->next, _chatMainGOBJ->previousOrdered, _chatMainGOBJ->nextOrdered);
    if (GOBJ_IsAlive(_chatMainGOBJ)) return;
    // OSReport("Initializing Chat Input Listener.... 0x%x\n", _chatMainGOBJ);
    GOBJ *gobj = GObj_Create(0x4, 0x5, 0x80);

    _chatMainGOBJ = gobj;

    GObj_AddUserData(gobj, 0x4, FreeChat, NULL);
    GObj_AddGXLink(gobj, GXLink_Common, 1, 129);
    GObj_AddProc(gobj, UpdateChat, 0x4);
}

/**
 * Checks for input and handles chat window
 */
static void UpdateChat(GOBJ *gobj) {
    (void)gobj;
    // if window is already created return
    if (GOBJ_IsAlive(_chatWindowGOBJ)) return;
    CreateAndOpenChatWindow();
}

static void CreateAndOpenChatWindow(void) {
    const int chatInput = PadGetChatInput(false);
    if (chatInput <= 0) return;

    SlpCSSDesc *slpCss = GetSlpCSSDT()->SlpCSSDatAddress;// Archive_GetPublicAddress(archive, "slpCSS");
    ChatWindowData *data = calloc(sizeof(ChatWindowData));

    // create chat window with required group id
    data->groupId = chatInput;
    data->slpCss = slpCss;
    data->framesLeft = CHAT_WINDOW_FRAMES;
    data->delayedFrames = CHAT_ALLOW_COMMAND_FRAMES; // Allow sending right away

    //OSReport("data->groupID = %i\n", data->groupId);
    GOBJ *gobj = _chatWindowGOBJ = GObj_Create(0x4, 0x5, 0x80);
    JOBJ *jobj = JOBJ_LoadJoint(slpCss->chatWindow->jobj);

    jobj->trans.X = isWidescreen() ? -35.0f : -20.0f;
    jobj->trans.Y = -16.5f;

    GObj_AddObject(gobj, 0x4, jobj);
    GObj_AddUserData(gobj, 4, FreeChatWindow, data);
    GObj_AddGXLink(gobj, GXLink_Common, 1, 129);
    GObj_AddProc(gobj, UpdateChatWindow, 0x4);

    SFX_PlayCommon(CHAT_SOUND_OPEN_WINDOW);
    GetSlpCSSDT()->chatWindowOpened = true;
}

/**
 * Proc for Chat Window that handles inputs and commands
 * 1 - Closes Window after X time has passed without input
 * 2 - Checks for input to Send Chat Command to Dolphin
 * 3 - Checks for input to Close Window
 */
static void UpdateChatWindow(GOBJ *gobj) {
    // OSReport("UpdateChatWindow\n");
    ChatWindowData *data = gobj->userdata;
    JOBJ *jobj = (JOBJ *) gobj->hsd_object;

    data->delayedFrames++; // Increase Frames Counter

    if (!data->text) {
        gobj->gx_pri = 128; // Hack to allow thing to be shown
        data->text = CreateChatWindowText(gobj, data->groupId);
        return;
    }

    // decrease frames
    data->framesLeft--;

    // Check inputs with window commands
    const int chatInput = PadGetChatInput(true);

    // Close Chat Window if B button pressed
    if (chatInput == PAD_BUTTON_B) {
        CloseChatWindow(jobj, data);
        return;
    }

    if (chatInput > 0) {
        // Should close and send chat message
        if (data->delayedFrames < CHAT_ALLOW_COMMAND_FRAMES) {
            return;
        } else if (CanAddNewChatMessage()) {
            data->delayedFrames = 0; // Reset frames counter since last message sent
            int chatCommand = (data->groupId << 4) + chatInput;
            SendOutgoingChatCommand(chatCommand);
            CloseChatWindow(jobj, data);
            SFX_PlayRaw(CHAT_SOUND_NEW_MESSAGE, 127, 64, 0, 0);
            return;
        } else {
            data->delayedFrames = 0; // Reset frames counter
            SFX_PlayCommon(CHAT_SOUND_BLOCK_MESSAGE);
            return;
        }
    }


    if (data->framesLeft <= 0) {
        CloseChatWindow(jobj, data);
    }

}

/**
 * Closes and destroy the chat window object
 */
static void CloseChatWindow(JOBJ *jobj, ChatWindowData *data) {
    JOBJ_SetFlagsAll(jobj, JOBJ_HIDDEN);
    Text *t = data->text;
    Text_Destroy(t);
    data->text = NULL;

    GObj_Destroy(_chatWindowGOBJ);
    GObj_RemoveProc(_chatWindowGOBJ);
    GetSlpCSSDT()->chatWindowOpened = false;
    _chatWindowGOBJ = NULL;
}

/**
 * Checks if any player has pressed a button that toggles
 * the chat window or a chat command
 */
static int PadGetChatInput(bool checkForCommands) {
    static const int normalInputs[] = {
        PAD_BUTTON_DPAD_UP,
        PAD_BUTTON_DPAD_LEFT,
        PAD_BUTTON_DPAD_RIGHT,
        PAD_BUTTON_DPAD_DOWN,
    };
    static const int windowCommands[] = {PAD_BUTTON_B};

    const int down = PadGet(stc_css_hmnport, PADGET_ENGINE)->down;
    for (unsigned int i = 0; i < ARRAY_COUNT(normalInputs); i++) {
        if (down & normalInputs[i]) return normalInputs[i];
    }

    if (checkForCommands) {
        for (unsigned int i = 0; i < ARRAY_COUNT(windowCommands); i++) {
            if (down & windowCommands[i]) return windowCommands[i];
        }
    }

    return -1;
}

/**
 * Sends EXI Command to Dolphin for a new chat message
 */
static void SendOutgoingChatCommand(int messageId) {
    OutgoingChatMessageBuffer *buffer = HSD_MemAlloc(sizeof(OutgoingChatMessageBuffer));
    buffer->cmd = SLIPPI_CMD_SendChatMessage;
    buffer->messageId = messageId;
//    OSReport("SendOutgoingChatCommand buffer cmd:%i, msgId:%i size: %i\n", buffer->cmd, buffer->messageId, sizeof(OutgoingChatMessageBuffer));
    ExiSlippi_Transfer(buffer, sizeof(OutgoingChatMessageBuffer), ExiSlippi_TransferMode_WRITE);

    HSD_Free(buffer);

#ifdef LOCAL_TESTING
    SlippiCSSDataTable *dt = GetSlpCSSDT();
    ExiSlippi_MatchState_Response *msrb = dt->msrb;
    CreateAndAddChatMessage(dt->SlpCSSDatAddress, msrb, 0, messageId);
#endif
}

#endif // SLIPPI_CSS_CHAT_C
