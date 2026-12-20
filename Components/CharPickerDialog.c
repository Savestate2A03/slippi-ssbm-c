#include "CharPickerDialog.h"

#include <mex.h>

#include "../Files.h"
#include "../Game/Sounds.h"
#include "../R13.h"
#include "CharStageIcon.h"

#define CPD_COLUMNS 7
#define CPD_LAST_ROW_START (CPD_LAST_INDEX - CPD_LAST_INDEX % CPD_COLUMNS)

static void SelectRandomChar(CharPickerDialog* cpd) {
  cpd->state.char_selection_idx = HSD_Randi(CPD_RANDOM_INDEX);
}

static void _SetPos(CharPickerDialog* cpd, Vec3 pos) {
  cpd->root_jobj->trans = pos;
  JOBJ_SetMtxDirtySub(cpd->root_jobj);
}

static void _InputsThink(GOBJ* gobj) {
  CharPickerDialog* cpd = gobj->userdata;
  if (!cpd->state.is_open) {
    return;
  }

  // Increment frame count
  cpd->state.open_frame_count++;

  // Skip input handling on the first frame of opening
  if (cpd->state.open_frame_count == 1) {
    return;
  }

  u64 scrollInputs = Pad_GetRapidHeld(stc_menu_singeplyport); // long delay between initial triggers, then frequent
  u64 downInputs   = Pad_GetDown(stc_menu_singeplyport);

  if (downInputs & HSD_BUTTON_A) {
    SFX_PlayCommon(CommonSound_ACCEPT); // Play "accept" sound
    if (cpd->state.char_selection_idx == CPD_RANDOM_INDEX) {
      // Select random char and reset color
      SelectRandomChar(cpd);
      cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, 0, 0);
    }
    CharPickerDialog_CloseDialog(cpd);
    cpd->on_close(cpd, true);
    return;
  } else if (downInputs & HSD_BUTTON_B) {
    SFX_PlayCommon(CommonSound_BACK); // Play "back" sound
    CharPickerDialog_CloseDialog(cpd);
    cpd->on_close(cpd, false);
    return;
  }

  if (downInputs & HSD_BUTTON_X) {
    // Increment color
    cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, cpd->state.char_color_idx, 1);
    SFX_PlayCommon(CommonSound_NEXT); // Play "next" sound
  } else if (downInputs & HSD_BUTTON_Y) {
    // Decrement color
    cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, cpd->state.char_color_idx, -1);
    SFX_PlayCommon(CommonSound_NEXT); // Play "next" sound
  }

  if (scrollInputs & (HSD_BUTTON_RIGHT | HSD_BUTTON_DPAD_RIGHT)) {
    // Handle a right input
    if (cpd->state.char_selection_idx >= CPD_LAST_INDEX) {
      cpd->state.char_selection_idx = CPD_LAST_ROW_START;
    } else if ((cpd->state.char_selection_idx + 1) % CPD_COLUMNS == 0) {
      cpd->state.char_selection_idx -= CPD_COLUMNS - 1;
    } else {
      cpd->state.char_selection_idx++;
    }

    // Reset color
    cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, 0, 0);
    SFX_PlayCommon(CommonSound_NEXT); // Play "next" sound
  } else if (scrollInputs & (HSD_BUTTON_LEFT | HSD_BUTTON_DPAD_LEFT)) {
    // Handle a left input
    if (cpd->state.char_selection_idx == CPD_LAST_ROW_START) {
      cpd->state.char_selection_idx = CPD_LAST_INDEX;
    } else if (cpd->state.char_selection_idx % CPD_COLUMNS == 0) {
      cpd->state.char_selection_idx += CPD_COLUMNS - 1;
    } else {
      cpd->state.char_selection_idx--;
    }

    // Reset color
    cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, 0, 0);
    SFX_PlayCommon(CommonSound_NEXT); // Play "next" sound
  } else if (scrollInputs & (HSD_BUTTON_DOWN | HSD_BUTTON_DPAD_DOWN)) {
    // Handle a down input
    const int next                = cpd->state.char_selection_idx + CPD_COLUMNS;
    cpd->state.char_selection_idx = next > CPD_LAST_INDEX ? next % CPD_COLUMNS : next;

    // Reset color
    cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, 0, 0);
    SFX_PlayCommon(CommonSound_NEXT); // Play "next" sound
  } else if (scrollInputs & (HSD_BUTTON_UP | HSD_BUTTON_DPAD_UP)) {
    if (cpd->state.char_selection_idx < CPD_COLUMNS) {
      // The last row ends at Random. Wrap to the last occupied slot in this column.
      const int bottom              = CPD_LAST_ROW_START + cpd->state.char_selection_idx;
      cpd->state.char_selection_idx = bottom > CPD_LAST_INDEX ? bottom - CPD_COLUMNS : bottom;
    } else {
      cpd->state.char_selection_idx -= CPD_COLUMNS;
    }

    // Reset color
    cpd->state.char_color_idx = cpd->get_next_color(cpd->state.char_selection_idx, 0, 0);
    SFX_PlayCommon(CommonSound_NEXT); // Play "next" sound
  }

  // Update which icon shows up selected
  for (int i = CKIND_FALCON; i <= CPD_LAST_INDEX; i++) {
    CSIcon_Select_State state = CSIcon_Select_State_NotSelected;
    u8 colorId                = 0;
    if (i == cpd->state.char_selection_idx) {
      state   = CSIcon_Select_State_Hover;
      colorId = cpd->state.char_color_idx;
    }

    // Only show stock icons on characters
    if (i < CPD_RANDOM_INDEX) {
      CSIcon_SetStockIconVisibility(cpd->char_icons[i], i == cpd->state.char_selection_idx);
      StockIcon_SetIcon(cpd->char_icons[i]->stock_icon, i, colorId);
    }
    CSIcon_SetSelectState(cpd->char_icons[i], state);
  }
}

CharPickerDialog* CharPickerDialog_Init(GUI_GameSetup* gui, CharPickerCloseCallback on_close,
                                        CharPickerColorCallback get_next_color) {
  CharPickerDialog* cpd = calloc(sizeof(CharPickerDialog));

  // Init char picker dialog jobj
  cpd->jobj_set  = gui->jobjs[GUI_GameSetup_JOBJ_CharDialog];
  cpd->gobj      = JOBJ_LoadSet(0, cpd->jobj_set, 0, 0, 3, 1, 0, GObj_Anim);
  cpd->root_jobj = cpd->gobj->hsd_object;

  // Store callback
  cpd->on_close       = on_close;
  cpd->get_next_color = get_next_color;

  // Connect CharStageIcons for each character to the dialog
  JOBJ* cur_joint = cpd->root_jobj->child->child->sibling->child;
  for (int i = CKIND_FALCON; i <= CPD_LAST_INDEX; i++) {
    cpd->char_icons[i] = CSIcon_Init(gui);
    // Assign material to chars / random
    const CSIcon_Material matIdx = i < CPD_RANDOM_INDEX ? CSIcon_ConvertCharToMat(i) : CSIcon_Material_Question;
    CSIcon_SetMaterial(cpd->char_icons[i], matIdx);

    // Attach icon to cur joint and move to next joint
    JOBJ_AddChild(cur_joint, cpd->char_icons[i]->root_jobj);
    cur_joint = cur_joint->sibling;
  }

  // Create GOBJ to handle inputs
  GOBJ* input_handler_gobj = GObj_Create(4, 0, 128);
  GObj_AddUserData(input_handler_gobj, 4, HSD_Free, cpd);
  GObj_AddProc(input_handler_gobj, _InputsThink, 0);

  // Initialize state
  CharPickerDialog_SetPos(cpd, (Vec3){0, 0, 0});
  CharPickerDialog_CloseDialog(cpd);

  return cpd;
}

void CharPickerDialog_Free(CharPickerDialog* cpd) {
  // Not implemented because we only initialize a very limited amount of these
}

void CharPickerDialog_SetPos(CharPickerDialog* cpd, Vec3 pos) {
  cpd->state.pos = pos;
  if (!cpd->state.is_open) {
    return;
  }

  _SetPos(cpd, pos);
}

void CharPickerDialog_OpenDialog(CharPickerDialog* cpd, u8 start_char_idx, u8 start_char_color) {
  cpd->state.is_open            = true;
  cpd->state.char_selection_idx = start_char_idx;
  cpd->state.char_color_idx     = start_char_color;
  cpd->state.open_frame_count   = 0;
  _SetPos(cpd, cpd->state.pos);
}

void CharPickerDialog_CloseDialog(CharPickerDialog* cpd) {
  cpd->state.is_open = false;
  _SetPos(cpd, (Vec3){0, 1000, 0});
}