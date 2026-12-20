#ifndef SLIPPI_CSS_CHAT_TEXT_C
#define SLIPPI_CSS_CHAT_TEXT_C

#include "Text.h"

#include "../../../Common.h"
#include "../../../Scenes/CSS/Chat/Chat.h"
#include "../../../Slippi.h"

const GXColor MSG_COLORS[] = {
    {255, 255, 255, 255}, // MSG_COLOR_WHITE
    {229, 76, 76, 255},   // MSG_COLOR_RED
    {59, 189, 255, 255},  // MSG_COLOR_BLUE
    {255, 203, 4, 255},   // MSG_COLOR_YELLOW
    {0, 178, 2, 255},     // MSG_COLOR_GREEN
    {255, 234, 47, 255},  // MSG_COLOR_CHAT_WINDOW (bright yellow)
    {201, 195, 135, 255}, // MSG_COLOR_CHAT_WINDOW_IDLE (pale yellow)
};

static int GetGroupIndex(int groupId) {
  switch (groupId) {
    case PAD_BUTTON_DPAD_UP:
      return 0;
    case PAD_BUTTON_DPAD_LEFT:
      return 1;
    case PAD_BUTTON_DPAD_RIGHT:
      return 2;
    case PAD_BUTTON_DPAD_DOWN:
      return 3;
    default:
      return -1;
  }
}

static const char* GetHeaderText(int groupId) {
  static const char* const HEADER_STRINGS[] = {
      "Page: Up",
      "Page: Left",
      "Page: Right",
      "Page: Down",
  };
  int groupIndex = GetGroupIndex(groupId);
  return HEADER_STRINGS[groupIndex];
}

static inline int GetMessageIndexFromId(int messageId) {
  switch (messageId) {
    case PAD_BUTTON_DPAD_UP:
      return 1;
    case PAD_BUTTON_DPAD_LEFT:
      return 2;
    case PAD_BUTTON_DPAD_RIGHT:
      return 3;
    case PAD_BUTTON_DPAD_DOWN:
      return 4;
    default:
      return messageId;
  }
}

const char* GetChatText(int groupId, int messageId, int playerIdx, bool useMessageIndex) {
  // OSReport("GetChatText groupId: %i, msgId: %i \n", groupId, messageId);

  int groupIndex = GetGroupIndex(groupId);
  int index      = useMessageIndex ? messageId : GetMessageIndexFromId(messageId);

  //	OSReport("GetChatText s: %s\n", ChatGroups[groupIndex][index]);

  return playerSettingsResp->settings[playerIdx].chatMessages[(groupIndex * 4) + (index - 1)];
};

Text* CreateChatWindowText(GOBJ* gobj, int groupId) {
  ExiSlippi_MatchState_Response* msrb = MSRB();
  // OSReport("Idx: %d\n", msrb->local_player_idx);

  Text* text = Text_CreateText(0, 0);
  // OSReport("text.gxLink: %i gxPri: %i", text->gobj->gx_link, text->gobj->gx_pri);

  text->kerning          = 1;
  text->align            = 0;
  text->trans.Z          = 0.0f;
  text->viewport_scale.X = 0.1f;
  text->viewport_scale.Y = 0.1f;

  float x      = isWidescreen() ? -452.0f : -300.0f;
  float offset = 0; // should change if widescreen

  // Create Header
  const char* title = GetHeaderText(groupId);
  int titleColor    = isConnected() ? MSG_COLOR_CHAT_WINDOW : MSG_COLOR_CHAT_WINDOW_IDLE;
  CreateSubtext(text, &MSG_COLORS[titleColor], false, NULL, title, 0.45f, x + offset, 79.0f, 0.0f);

  // Create Labels
  float labelX = x + 15.0f;
  for (int i = CHAT_STR_UP; i <= CHAT_STR_DOWN; i++) {
    float margin      = 25.0f * (i + 1); // starts with 2 lines from header
    float yPos        = 79.0f + margin;
    const char* label = GetChatText(groupId, i, msrb->local_player_idx, true);

    int labelId = Text_AddSubtext(text, labelX + offset, yPos, "%.*s", EXI_CHAT_MESSAGE_SIZE, label);
    Text_SetScale(text, labelId, 0.45f, 0.45f);
    Text_SetColor(text, labelId, &MSG_COLORS[MSG_COLOR_WHITE]);
  }

  return text;
}

#endif // SLIPPI_CSS_CHAT_TEXT_C
