#include "Slippi.h"

extern const SlippiCSSDataTableRef Slippi_CSSDataRef;

// Both symbols resolve to FG_CreateSubtext. Mode 2 returns a new text object.
Text* _internal_createSlippiPremadeText(int textId, int useSlippiId, int textType, int gx_link, float x, float y, float z,
                                        float scale);

// Modes 0 (plain) and 1 (outlined) return the subtext index.
int _internal_createSubtext(Text* text, const GXColor* color, int textType, const GXColor* outlineColor, const char* format,
                            float scale, float x, float y, float unused_f4, float unused_f5, float outlineSize);

Text* CreateSlippiPremadeText(int playerIndex, int messageId, int gx_link, float x, float y, float z, float scale) {
  return _internal_createSlippiPremadeText(playerIndex, messageId, 2, gx_link, x, y, z, scale);
}

int CreateSubtext(Text* text, const GXColor* color, bool includeOutline, const GXColor* outlineColor, const char* format,
                  float scale, float x, float y, float outlineSize) {
  return _internal_createSubtext(text, color, includeOutline ? 1 : 0, outlineColor, format, scale, x, y, 0.0f /* unused */,
                                 0.0f /* unused */, outlineSize);
}

/** Functions **/
/**
 * Gets Slippi CSS Data Table
 * */
SlippiCSSDataTable* GetSlpCSSDT(void) {
  return Slippi_CSSDataRef.dt;
}

/**
 * Gets Match State Response Buffer
 * */
ExiSlippi_MatchState_Response* MSRB(void) {
  return GetSlpCSSDT()->msrb;
}

/**
 * Finds the number of remote players connected
 * TODO: do this smarter (make MSRB return remote player count from dolphin)
 * */
int GetRemotePlayerCount(void) {
  u8 i = 0;
  if (strlen(MSRB()->p1_name) > 0 && strcmp(MSRB()->p1_name, MSRB()->local_name) != 0) i++;
  if (strlen(MSRB()->p2_name) > 0 && strcmp(MSRB()->p2_name, MSRB()->local_name) != 0) i++;
  if (strlen(MSRB()->p3_name) > 0 && strcmp(MSRB()->p3_name, MSRB()->local_name) != 0) i++;
  if (strlen(MSRB()->p4_name) > 0 && strcmp(MSRB()->p4_name, MSRB()->local_name) != 0) i++;
  return i;
  // 	return MSRB()->remotePlayerCount;
}

/**
 * Checks if on Online CSS
 * */
bool IsSlippiOnlineCSS(void) {
  return stc_css_scene_info.minor_curr == MNRKIND_TITLE && stc_css_scene_info.major_curr == MJRKIND_HANYUTESTCSS;
}

/**
 * Checks if on CSS Name Entry Screen
 */
bool IsOnCSSNameEntryScreen(void) {
  return stc_css_exitkind != 0;
}

/**
 * Check if currently connected to an opponent
 * @return
 */
bool isConnected(void) {
  return MSRB()->mm_state == ExiSlippi_MmState_CONNECTION_SUCCESS;
}

/**
 * Checks if game is on widescreen mode
 * */
bool isWidescreen(void) {
  return stc_slippi_is_widescreen != 0;
}
