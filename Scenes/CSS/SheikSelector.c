#include "SheikSelector.h"
#include "../../Common.h"

static const float SELECTOR_CENTER_X = -13.f;
static const float SELECTOR_CENTER_Y = -21.25f;
static const float TAP_TARGET_WIDTH = 3.5f;
static const float TAP_TARGET_HEIGHT = 3.0f;

static const float ACTIVE_ALPHA = 1.0f;
static const float INACTIVE_ALPHA = 0.4f;
static const float HOVER_ALPHA = 0.75f;

static bool isInNameEntry;
static JOBJ *selectorJobj;

static void SetSelectedChar(u8 ckind) {
  stc_css_minorscene->data.data.players[stc_css_hmnport].c_kind = ckind;

  // Change nametag to say Sheik or Zelda
  stc_css_icon_data.char_kind = ckind;

  CSS_PlayFighterName(ckind);
  CSS_UpdateCSP(0);
}

static u8 GetSelectedChar(void) {
  u8 selectedChar = ACCESS_U8(0x8043208f);
  return selectedChar;
}

static Vec2 GetCursorPos(void) {
  CSSPlayerData *cssPlayerData = ACCESS_PTR(0x804A0BC0);
  return cssPlayerData->position;
}

void InitSheikSelector(void) {
  SlippiCSSDataTable *dt = GetSlpCSSDT();
  SlpCSSDesc *slpCss = dt->SlpCSSDatAddress;

  GOBJ *selectorGobj = GObj_Create(0x4, 0x5, 0x80);
  selectorJobj = JOBJ_LoadJoint(slpCss->sheikSelector);

  selectorJobj->trans.X = -8.f;
  selectorJobj->trans.Y = -22.5f;

  JOBJ_SetMtxDirtySub(selectorJobj);

  GObj_AddObject(selectorGobj, 0x4, selectorJobj);
  GObj_AddGXLink(selectorGobj, GXLink_Common, 1, 129);

  isInNameEntry = IsOnCSSNameEntryScreen();
}

static void UpdateSelectorAlphas(bool zeldaHovered, bool sheikHovered) {
  JOBJ *zeldaIcon = selectorJobj->child;
  JOBJ *sheikIcon = selectorJobj->child->sibling;

  u8 selectedChar = GetSelectedChar();

  bool sheikSelected = selectedChar == CKIND_SHEIK;
  bool zeldaSelected = selectedChar == CKIND_ZELDA;

  float zeldaAlpha = INACTIVE_ALPHA;
  float sheikAlpha = INACTIVE_ALPHA;

  if (zeldaHovered) {
    zeldaAlpha = HOVER_ALPHA;
  }
  if (sheikHovered) {
    sheikAlpha = HOVER_ALPHA;
  }

  if (zeldaSelected) {
    zeldaAlpha = ACTIVE_ALPHA;
  }
  if (sheikSelected) {
    sheikAlpha = ACTIVE_ALPHA;
  }

  JOBJ_SetAllAlpha(zeldaIcon, zeldaAlpha);
  JOBJ_SetAllAlpha(sheikIcon, sheikAlpha);
}

void UpdateSheikSelector(void) {
  bool wasInNameEntry = isInNameEntry;
  isInNameEntry = IsOnCSSNameEntryScreen();

  if (isInNameEntry) {
    return;
  }

  if (wasInNameEntry) {
    // When we come back from name entry, we need to re-init our gobj.
    // All Gobj's get destroyed by fn 8022f138 when entering name entry so we shouldn't be
    // leaking memory by re-initializing here
    InitSheikSelector();
  }

  // If sheik / zelda not selected, hide selector UI
  u8 selectedChar = GetSelectedChar();
  if (selectedChar != CKIND_SHEIK && selectedChar != CKIND_ZELDA) {
    // Hide selector UI
    JOBJ_SetAllAlpha(selectorJobj, 0.f);
    return;
  }

  bool isLockedIn = MSRB()->is_local_player_ready;
  if (isLockedIn) {
    // Show selector but dont let it be interactable while we are locked in.
    // We still need to update the alphas cause if we just game from name entry
    // both would show up as selected if we didn't run this logic. By passing false
    // twice though we avoid any potential hover states from showing.
    UpdateSelectorAlphas(false, false);
    return;
  }

  // Show selector UI
  JOBJ_SetAllAlpha(selectorJobj, 1.f);

  // Get inputs and cursor pos
  u64 downInputs = Pad_GetDown(stc_css_hmnport);
  Vec2 cursorPos = GetCursorPos();

  bool sheikHovered = false;
  bool zeldaHovered = false;

  for (int i = 0; i < 2; i++) {
    bool isSheik = i == 1;

    // Check if cursor is at the height of the selector
    const float BUTTON_TOP = SELECTOR_CENTER_Y + (TAP_TARGET_HEIGHT / 2.0f);
    const float BUTTON_BOTTOM = SELECTOR_CENTER_Y - (TAP_TARGET_HEIGHT / 2.0f);
    if (cursorPos.Y > BUTTON_TOP || cursorPos.Y < BUTTON_BOTTOM) {
      continue;
    }

    // Check if cursor is within the bounds of this button
    const float BUTTON_LEFT = SELECTOR_CENTER_X - (!isSheik ? TAP_TARGET_WIDTH : 0);
    const float BUTTON_RIGHT = SELECTOR_CENTER_X + (isSheik ? TAP_TARGET_WIDTH : 0);
    if (cursorPos.X < BUTTON_LEFT || cursorPos.X > BUTTON_RIGHT) {
      continue;
    }

    // Manage hovered flags
    sheikHovered = isSheik;
    zeldaHovered = !isSheik;

    // Now check for button press to see if we should change characters
    bool aButtonPressed = downInputs & HSD_BUTTON_A;
    if (!aButtonPressed) {
      continue;
    }

    // A was pressed, change character
    SetSelectedChar(isSheik ? CKIND_SHEIK : CKIND_ZELDA);
  }

  UpdateSelectorAlphas(zeldaHovered, sheikHovered);
}
