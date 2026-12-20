#ifndef SLIPPI_CSS_CHAT_TEXT_H
#define SLIPPI_CSS_CHAT_TEXT_H

#include "../../../Slippi.h"

enum CHAT_LABELS {
  CHAT_STR_HEADER,
  CHAT_STR_UP,
  CHAT_STR_LEFT,
  CHAT_STR_RIGHT,
  CHAT_STR_DOWN
};

enum MSG_COLOR_NAMES {
  MSG_COLOR_WHITE,
  MSG_COLOR_RED,
  MSG_COLOR_BLUE,
  MSG_COLOR_YELLOW,
  MSG_COLOR_GREEN,
  MSG_COLOR_CHAT_WINDOW,     // bright yellow
  MSG_COLOR_CHAT_WINDOW_IDLE // pale yellow
};

extern const GXColor MSG_COLORS[];

const char* GetChatText(int groupId, int messageId, int playerIdx, bool useMessageIndex);
Text* CreateChatWindowText(GOBJ* gobj, int groupId);

#endif // SLIPPI_CSS_CHAT_TEXT_H
