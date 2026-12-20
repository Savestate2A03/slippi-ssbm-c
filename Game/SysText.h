#ifndef GAME_SYS_TEXT_H
#define GAME_SYS_TEXT_H

#include <mex.h>
#include <stdbool.h>

#include "../Common.h"

// Extracted and refactored from https://github.com/AltimorTASDK/ssbm-1.03/blob/master/src/mod/src/melee/text.h
enum TEXT_OP_CODE {
  TEXT_OP_CODE_END               = 0x00,
  TEXT_OP_CODE_RESET             = 0x01,
  TEXT_OP_CODE_DELETE_PRECEDING  = 0x02,
  TEXT_OP_CODE_LINE_BREAK        = 0x03,
  TEXT_OP_CODE_ZERO_WIDTH        = 0x04,
  TEXT_OP_CODE_PAUSE             = 0x05,
  TEXT_OP_CODE_TYPE_SPEED        = 0x06,
  TEXT_OP_CODE_OFFSET            = 0x07,
  TEXT_OP_CODE_SET_POINTER_SUB   = 0x08,
  TEXT_OP_CODE_SET_POINTER       = 0x09,
  TEXT_OP_CODE_SPACING           = 0x0a,
  TEXT_OP_CODE_RESET_SPACING     = 0x0b,
  TEXT_OP_CODE_COLOR             = 0x0c,
  TEXT_OP_CODE_CLEAR_COLOR       = 0x0d,
  TEXT_OP_CODE_SCALE             = 0x0e,
  TEXT_OP_CODE_RESET_SCALE       = 0x0f,
  TEXT_OP_CODE_CENTERED          = 0x10,
  TEXT_OP_CODE_RESET_CENTERED    = 0x11,
  TEXT_OP_CODE_LEFT_ALIGNED      = 0x12,
  TEXT_OP_CODE_RESET_LEFT_ALIGN  = 0x13,
  TEXT_OP_CODE_RIGHT_ALIGNED     = 0x14,
  TEXT_OP_CODE_RESET_RIGHT_ALIGN = 0x15,
  TEXT_OP_CODE_KERNING           = 0x16,
  TEXT_OP_CODE_NO_KERNING        = 0x17,
  TEXT_OP_CODE_FITTING           = 0x18,
  TEXT_OP_CODE_NO_FITTING        = 0x19,
  TEXT_OP_CODE_SPACE             = 0x1a,
  TEXT_OP_CODE_COMMON_CHARACTER  = 0x20,
  TEXT_OP_CODE_SPECIAL_CHARACTER = 0x40
};

typedef struct SysText {
  u8* chars;
  int charsCount; // Encoded bytes excluding the final TEXT_OP_CODE_END
  int capacity;   // Bytes available before the end marker
} SysText;

// NOTE: Each builder returns OWNED components!
//       Release each with st_destroy or pass it in to st_build
SysText* st_create(void);
void st_destroy(SysText* component);

SysText* st_push(SysText* tb, int charCount, ...);
SysText* st_color(u8 r, u8 g, u8 b);
SysText* st_end_color(void);
SysText* st_kern(void);
SysText* st_space(void);
SysText* st_end_kern(void);
SysText* st_left(void);
SysText* st_end_left(void);
SysText* st_center(void);
SysText* st_end_center(void);
SysText* st_right(void);
SysText* st_end_right(void);
SysText* st_fit(void);
SysText* st_end_fit(void);
SysText* st_scale(u16 x, u16 y);
SysText* st_reset_scale(void);
SysText* st_offset(s16 x, s16 y);
SysText* st_pause(u16 delay);
SysText* st_type_speed(u16 per_char, u16 per_line);
SysText* st_br(void);
SysText* st_character(int ch, bool isShiftJis);
SysText* st_build_text(const char* str, bool isShiftJis);
SysText* st_text(const char* str);
SysText* st_sjis_text(const char* str);
// NOTE: Fixed-width fields might have no trailing NUL...
//       Never read past maxBytes!
SysText* st_sjis_text_n(const char* str, unsigned int maxBytes);

// NOTE: Consumes all components! including on failure...
//       Each argument must be separately owned.
SysText* st_build(int componentsCount, ...);

#endif // GAME_SYS_TEXT_H
