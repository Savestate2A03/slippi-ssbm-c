#ifndef SLIPPI_CORE_CHAT_NOTIFICATION_C
#define SLIPPI_CORE_CHAT_NOTIFICATION_C

#include "ChatNotifications.h"
#include "Text.h"
#include "../../../Common.h"
#include "../../../Game/Sounds.h"

// Forward-declared local functions
static void UpdateChatNotifications(GOBJ *gobj);
static SysText *BuildChatTextData(const ExiSlippi_MatchState_Response *msrb, int playerIndex, int messageId);
static Text *CreateChatMessageTextFromSubText(NotificationMessage *msg);
static Text *CreateChatMessageTextFromLocalSysText(NotificationMessage *msg);
static Text *CreateChatMessageTextFromEXIDevice(NotificationMessage *msg);
static bool IsValidChatGroupId(int groupId);
static bool IsSpecialChatMessageId(int messageId);
static bool IsValidChatMessageId(int messageId);

static int ChatMessagesLocalCount = 0;
static int ChatMessagesRemoteCount = 0;
static GOBJ *_chatNotificationsGOBJ = NULL;

static void FreeChatNotifications(void *ptr) {
    _chatNotificationsGOBJ = NULL;
}

void ListenForChatNotifications(void) {
    if (GOBJ_IsAlive(_chatNotificationsGOBJ)) return;
    // OSReport("ListenForChatNotifications\n");

    ChatMessagesLocalCount = 0;
    ChatMessagesRemoteCount = 0;

    GOBJ *gobj = GObj_Create(0x4, 0x5, 0x80);

    _chatNotificationsGOBJ = gobj;

    GObj_AddUserData(gobj, 0x4, FreeChatNotifications, NULL);
    GObj_AddGXLink(gobj, GXLink_Common, 1, 129);
    GObj_AddProc(gobj, UpdateChatNotifications, 0x4);
}

static void UpdateChatNotifications(GOBJ *gobj) {
    (void)gobj;
    SlippiCSSDataTable *dt = GetSlpCSSDT();
    ExiSlippi_MatchState_Response *msrb = dt->msrb;

    int messageId = 0;
    int playerIndex = msrb->chat_msg_player_idx;

    if (playerIndex >= 0) {

        if (msrb->usr_chat_msg_id) {
            messageId = msrb->usr_chat_msg_id;
        } else if (msrb->opp_chat_msg_id) {
            messageId = msrb->opp_chat_msg_id;
        }
    }

    if (messageId <= 0) return;
    if (playerIndex < 0 || playerIndex > 3) return;

    int groupId = messageId >> 4; // 18 >> 4 == 1
    int finalMessageId = (groupId << 4) ^ messageId; // 18 XOR 10 == 8
    bool isValidStandardMsg = IsValidChatGroupId(groupId) && IsValidChatMessageId(finalMessageId);
    bool isSpecialMessage = IsSpecialChatMessageId(messageId);
    if (!isValidStandardMsg && !isSpecialMessage) {
        // OSReport("Invalid Chat Command: %i!\n", messageId);
        return;
    }
    CreateAndAddChatMessage(dt->SlpCSSDatAddress, msrb, playerIndex, messageId);
}

static void FreeChatMessage(void *ptr) {
    if (!ptr) return;

    NotificationMessage *chatMessage = (NotificationMessage *) ptr;
    bool isLocalMessage = chatMessage->playerIndex == MSRB()->local_player_idx;

    if (isLocalMessage) {
        ChatMessagesLocalCount--;
    } else {
        ChatMessagesRemoteCount--;
    }
    //OSReport("Free -> Local: %i Remote: %i\n", ChatMessagesLocalCount, ChatMessagesRemoteCount);
    DestroyNotificationMessage(chatMessage);
}

static NotificationMessage *CreateChatMessage(int playerIndex, int messageId) {
    NotificationMessage *msg = calloc(sizeof(NotificationMessage));
    if (!msg) return NULL;

    msg->type = SLP_NOT_CHAT;
    msg->state = SLP_NOT_STATE_STARTING;
    msg->framesLeft = CHAT_FRAMES;
    msg->animationFrames = CHAT_FRAMES;
    msg->playerIndex = playerIndex;
    msg->messageId = messageId;
    msg->destructorFunc = FreeChatMessage;

    return msg;
}

void CreateAndAddChatMessage(SlpCSSDesc *slpCss, ExiSlippi_MatchState_Response *msrb, int playerIndex, int messageId) {
    bool isLocalMessage = playerIndex == msrb->local_player_idx;
    // Prevent going over the limit
    if ((ChatMessagesRemoteCount + ChatMessagesLocalCount) >= NOTIFICATION_MESSAGE_SET_LENGTH)
        return;

    NotificationMessage *chatMessage = CreateChatMessage(playerIndex, messageId);
    if (!chatMessage) return;

    Text *(*createText)(NotificationMessage *);
    switch (CHAT_MESSAGE_GEN_TYPE) {
        case CHAT_MESSAGE_GEN_TYPE_SUBTEXT:
            createText = CreateChatMessageTextFromSubText;
            break;
        case CHAT_MESSAGE_GEN_TYPE_EXI:
            createText = CreateChatMessageTextFromEXIDevice;
            break;
        case CHAT_MESSAGE_GEN_TYPE_SYSTEXT:
        default:
            // Encode before grabbing notification slot...
            // Positioning needs the ID
            chatMessage->textData = BuildChatTextData(msrb, playerIndex, messageId);
            if (!chatMessage->textData) {
                DestroyNotificationMessage(chatMessage);
                return;
            }
            createText = CreateChatMessageTextFromLocalSysText;
            break;
    }

    if (!CreateAndAddNotificationMessage(slpCss, chatMessage)) {
        DestroyNotificationMessage(chatMessage);
        return;
    }
    chatMessage->text = createText(chatMessage);
    if (chatMessage->text) {
        SFX_Play(CHAT_SOUND_NEW_MESSAGE);
    } else {
        // Already registered, so instead release the slot
        // and balance the counters on the next update
        chatMessage->state = SLP_NOT_STATE_CLEANUP;
        chatMessage->framesLeft = 0;
    }

    if (isLocalMessage) {
        ChatMessagesLocalCount++;
    } else {
        ChatMessagesRemoteCount++;
    }
    //OSReport("Local: %i Remote: %i\n", ChatMessagesLocalCount, ChatMessagesRemoteCount);
}

//{SPT_CHAT_P1, "<LEFT><KERN><COLOR, 229, 76, 76>%s:<S><COLOR, 255, 255, 255>%s<END>"},
//{SPT_CHAT_P2, "<LEFT><KERN><COLOR, 59, 189, 255>%s:<S><COLOR, 255, 255, 255>%s<END>"},
//{SPT_CHAT_P3, "<LEFT><KERN><COLOR, 255, 203, 4>%s:<S><COLOR, 255, 255, 255>%s<END>"},
//{SPT_CHAT_P4, "<LEFT><KERN><COLOR, 0, 178, 2>%s:<S><COLOR, 255, 255, 255>%s<END>"},
//{SPT_LOGOUT, "<FIT><COLOR, 243, 75, 75>Are<S>You<COLOR, 0, 175, 75><S>Sure?<END>"},
//{SPT_CHAT_DISABLED, "<LEFT><KERN><COLOR, 0, 178, 2>%s<S><COLOR, 255, 255, 255>has<S>chat<S>disabled<S><END>"},

static SysText *ChatTextColor(enum MSG_COLOR_NAMES index) {
    const GXColor *color = &MSG_COLORS[index];
    return st_color(color->r, color->g, color->b);
}

static const char *GetChatPlayerName(const ExiSlippi_MatchState_Response *msrb, int playerIndex) {
    const char *const playerNames[] = {
        msrb->p1_name,
        msrb->p2_name,
        msrb->p3_name,
        msrb->p4_name
    };

    if ((unsigned int)playerIndex >= ARRAY_COUNT(playerNames))
        return NULL;

    return playerIndex == msrb->local_player_idx ? msrb->local_name : playerNames[playerIndex];
}

static SysText *BuildChatTextData(const ExiSlippi_MatchState_Response *msrb, int playerIndex, int messageId) {
    const char *playerName = GetChatPlayerName(msrb, playerIndex);
    if (!playerName) return NULL;
#ifdef LOCAL_TESTING
    if (!playerName[0]) playerName = "Player";
#endif
    SysText *name = st_sjis_text_n(playerName, EXI_PLAYER_NAME_SIZE);
    if (!name) return NULL;

    if (messageId == CHAT_MESSAGE_ID_DISABLED) {
        return st_build(
            7, st_left(), st_kern(),
            ChatTextColor(MSG_COLOR_GREEN),
            name, st_space(), ChatTextColor(MSG_COLOR_WHITE),
            st_text("has chat disabled")
        );
    }

    // Dolphin packs the group and message into the high and low nibbles
    const char *message = GetChatText(messageId >> 4, messageId & 0xF, playerIndex, false);
    static const enum MSG_COLOR_NAMES playerColors[] = {
        MSG_COLOR_RED, MSG_COLOR_BLUE, MSG_COLOR_YELLOW, MSG_COLOR_GREEN,
    };

    return st_build(
        8, st_left(), st_kern(), ChatTextColor(playerColors[playerIndex]),
        name, st_text(":"), st_space(), ChatTextColor(MSG_COLOR_WHITE),
        st_sjis_text_n(message, EXI_CHAT_MESSAGE_SIZE)
    );
}

static Text *CreateChatMessageTextFromSubText(NotificationMessage *msg) {
    const ExiSlippi_MatchState_Response *msrb = MSRB();
    const char *playerName = GetChatPlayerName(msrb, msg->playerIndex);
    if (!playerName) return NULL;

    Text *text = Text_CreateTextWithGX(0, 0, 3, 129);
    text->kerning = 1;
    text->align = 0;
    text->trans.Z = 5.0f;

    float textScale = 0.1;
    text->viewport_scale.X = textScale;
    text->viewport_scale.Y = textScale;

    text->hidden = true; // hide by default

    // Dolphin returns the group and message id joined together so we need to split them
    int groupId = msg->messageId >> 4;
    int messageId = (groupId << 4) ^ msg->messageId;
    const char *message = GetChatText(groupId, messageId, msg->playerIndex, false);
    float xPos = isWidescreen() ? -446.0f : -296.0f;
    float yPos = -252.0f + ((msg->id) * 32.0f);
    int colorIndex = msrb->local_player_idx + 1;
    float scale = 0.4f;

    int nameLength = 0;
    while (nameLength < EXI_PLAYER_NAME_SIZE && playerName[nameLength]) nameLength++;

    int nameId = Text_AddSubtext(text, xPos, yPos, "%.*s: ", nameLength, playerName);
    Text_SetScale(text, nameId, scale, scale);
    Text_SetColor(text, nameId, &MSG_COLORS[colorIndex]);

    float messageX = xPos + (nameLength + 2) * 6.8f; // Include the ": " separator.
    int messageSubtextId = Text_AddSubtext(text, messageX, yPos, "%.*s", EXI_CHAT_MESSAGE_SIZE, message);
    Text_SetScale(text, messageSubtextId, scale, scale);
    Text_SetColor(text, messageSubtextId, &MSG_COLORS[MSG_COLOR_WHITE]);

    return text;
}

static Text *CreateChatMessageTextFromLocalSysText(NotificationMessage *msg) {
    float x = isWidescreen() ? -44.5f : -29.5f;
    float y = -23.25f + (msg->id * 3.2f);

    TextCanvas *canvas = stc_textcanvas_first;
    if (!canvas) return NULL;
    const u8 gxLink = canvas->gx_link;
    const u8 gxPri = canvas->gx_pri;
    canvas->gx_link = 3;
    canvas->gx_pri = 129;
    Text *text = Text_CreateText2(0, 0, x, y, 5.0f, 20.0f, 20.0f);
    canvas->gx_link = gxLink;
    canvas->gx_pri = gxPri;
    if (!text) return NULL;

    text->hidden = true; // hide by default
    text->scale.X = 0.04f;
    text->scale.Y = 0.04f;
    Text_SetSisText(text, 0);
    text->text_start = msg->textData->chars;

    return text;
}

static Text *CreateChatMessageTextFromEXIDevice(NotificationMessage *msg) {
    // Hack the text alloc info to use a different gx
    stc_textcanvas_first->gx_link = 3;
    stc_textcanvas_first->gx_pri = 129;
    float x = isWidescreen() ? -44.5f : -29.5f;
    Text *text = CreateSlippiPremadeText(msg->playerIndex + 1, msg->messageId, 0, x, -23.25f + (msg->id * 3.2f),
                                         5.0f, 0.04f);
    stc_textcanvas_first->gx_link = 1;
    stc_textcanvas_first->gx_pri = 0x80;

    text->hidden = true; // hide by default

    return text;
}

/**
 * Max number of messages a user can send locally
 * Halves the amount of messages allowed if the player count > 2
 * @return
 */
static int GetMaxAllowedLocalMessages(void) {
    int res = GetRemotePlayerCount() > 1 ? CHAT_MAX_PLAYER_MESSAGES / 2 : CHAT_MAX_PLAYER_MESSAGES;
    return res;
}

bool CanAddNewChatMessage(void) {
    return CanAddNewMessage() && ChatMessagesLocalCount < GetMaxAllowedLocalMessages();
}

static bool IsValidChatGroupId(int groupId) {
    switch (groupId) {
        case PAD_BUTTON_DPAD_UP:
        case PAD_BUTTON_DPAD_LEFT:
        case PAD_BUTTON_DPAD_RIGHT:
        case PAD_BUTTON_DPAD_DOWN:
            return true;
        default:
            return false;
    }

    return false;
};

static bool IsSpecialChatMessageId(int messageId) {
    switch (messageId) {
        case CHAT_MESSAGE_ID_DISABLED:
            return true;
    }
    return false;
}

static bool IsValidChatMessageId(int messageId) {
    // For now use same logic
    return IsValidChatGroupId(messageId);
}

#endif // SLIPPI_CORE_CHAT_NOTIFICATION_C
