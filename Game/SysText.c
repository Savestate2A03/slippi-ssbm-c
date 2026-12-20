#ifndef GAME_SYS_TEXT_C
#define GAME_SYS_TEXT_C

#include "SysText.h"

#include <limits.h>
#include <stdarg.h>

// clang-format off

static const u16 CHAR_MAP[] = {
  /* -------------------------------- LATIN CHARACTERS -------------------------------- */
  // digits
  U'0', U'1', U'2', U'3', U'4', U'5', U'6', U'7', U'8', U'9',
  // letters
  U'A', U'B', U'C', U'D', U'E', U'F', U'G', U'H', U'I', U'J', U'K', U'L', U'M',
  U'N', U'O', U'P', U'Q', U'R', U'S', U'T', U'U', U'V', U'W', U'X', U'Y', U'Z',
  U'a', U'b', U'c', U'd', U'e', U'f', U'g', U'h', U'i', U'j', U'k', U'l', U'm',
  U'n', U'o', U'p', U'q', U'r', U's', U't', U'u', U'v', U'w', U'x', U'y', U'z',

  /* ------------------------------------ HIRAGANA ------------------------------------ */
  // a (vowels + sutegana)
  U'ぁ', U'あ', U'ぃ', U'い', U'ぅ', U'う', U'ぇ', U'え', U'ぉ', U'お',
  // k & g
  U'か', U'が', U'き', U'ぎ', U'く', U'ぐ', U'け', U'げ', U'こ', U'ご',
  // s & z
  U'さ', U'ざ', U'し', U'じ', U'す', U'ず', U'せ', U'ぜ', U'そ', U'ぞ',
  // t & d
  U'た', U'だ', U'ち', U'ぢ', U'っ', U'つ', U'づ', U'て', U'で', U'と',  U'ど',
  // n
  U'な', U'に', U'ぬ', U'ね', U'の',
  // h, b, p
  U'は', U'ば', U'ぱ', U'ひ', U'び', U'ぴ', U'ふ', U'ぶ', U'ぷ', U'へ', U'べ', U'ぺ', U'ほ', U'ぼ', U'ぽ',
  // m
  U'ま', U'み', U'む', U'め', U'も',
  // y
  U'ゃ', U'や', U'ゅ', U'ゆ', U'ょ', U'よ',
  // r
  U'ら', U'り', U'る', U'れ', U'ろ',
  // w
  U'ゎ', U'わ', U'を', U'ん',

  /* ------------------------------------ KATAKANA ------------------------------------ */
  // a (vowels + sutegana)
  U'ァ', U'ア', U'ィ', U'イ', U'ゥ', U'ウ', U'ェ', U'エ', U'ォ', U'オ',
  // k & g
  U'カ', U'ガ', U'キ', U'ギ', U'ク', U'グ', U'ケ', U'ゲ', U'コ', U'ゴ',
  // s & z
  U'サ', U'ザ', U'シ', U'ジ', U'ス', U'ズ', U'セ', U'ゼ', U'ソ', U'ゾ',
  // t & d
  U'タ', U'ダ', U'チ', U'ヂ', U'ッ', U'ツ', U'ヅ', U'テ', U'デ', U'ト', U'ド',
  // n
  U'ナ', U'ニ', U'ヌ', U'ネ', U'ノ',
  // h, b, p
  U'ハ', U'バ', U'パ', U'ヒ', U'ビ', U'ピ', U'フ', U'ブ', U'プ', U'ヘ', U'ベ', U'ペ', U'ホ', U'ボ', U'ポ',
  // m
  U'マ', U'ミ', U'ム', U'メ', U'モ',
  // y
  U'ャ', U'ヤ', U'ュ', U'ユ', U'ョ', U'ヨ',
  // r
  U'ラ', U'リ', U'ル', U'レ', U'ロ',
  // w, syllabic n, extended katakana
  U'ヮ', U'ワ', U'ヲ', U'ン', U'ヴ', U'ヵ', U'ヶ',

  /* ----------------------------- PUNCTUATION & SYMBOLS ------------------------------ */
  // cjk space & punctuation
  U'　', U'、', U'。',
  // standard punctuation
  U',', U'.', U'•', U':', U';', U'?', U'!', U'^', U'_', U'—', U'/', U'~', U'|', U'\'', U'"',
  // brackets
  U'(', U')', U'[', U']', U'{', U'}',
  // math
  U'+', U'-', U'×', U'=', U'<', U'>',
  // other symbols
  U'¥', U'$', U'%', U'#', U'&', U'*', U'@',

  /* ------------------------------------- KANJI -------------------------------------- */
  // sorted by unicode order
  U'扱', U'押', U'軍', U'源', U'個', U'込', U'指', U'示', U'取', U'書', U'詳', U'人', U'生',
  U'説', U'体', U'団', U'電', U'読', U'発', U'抜', U'閑', U'本', U'明'
};

static const u16 HEX_MAP[] = {
  //   0       1       2       3       4       5       6       7       8       9
  0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039,
  //   A       B       C       D       E       F       G       H       I       J       K       L       M
  0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048, 0x0049, 0x004a, 0x004b, 0x004c, 0x004d,
  //   N       O       P       Q       R       S       T       U       V       W       X       Y       Z
  0x004e, 0x004f, 0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005a,
  //   a       b       c       d       e       f       g       h       i       j       k       l       m
  0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006a, 0x006b, 0x006c, 0x006d,
  //   n       o       p       q       r       s       t       u       v       w       x       y       z
  0x006e, 0x006f, 0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007a,

  //  ぁ      あ      ぃ      い      ぅ      う      ぇ      え      ぉ      お
  0x829F, 0x82A0, 0x82A1, 0x82A2, 0x82A3, 0x82A4, 0x82A5, 0x82A6, 0x82A7, 0x82A8,
  //  か      が      き      ぎ      く      ぐ      け      げ      こ      ご
  0x82A9, 0x82AA, 0x82AB, 0x82AC, 0x82AD, 0x82AE, 0x82AF, 0x82B0, 0x82B1, 0x82B2,
  //  さ      ざ      し      じ      す      ず      せ      ぜ      そ      ぞ
  0x82B3, 0x82B4, 0x82B5, 0x82B6, 0x82B7, 0x82B8, 0x82B9, 0x82BA, 0x82BB, 0x82BC,
  //  た      だ      ち      ぢ      っ      つ      づ      て      で      と       ど
  0x82BD, 0x82BE, 0x82BF, 0x82C0, 0x82C1, 0x82C2, 0x82C3, 0x82C4, 0x82C5, 0x82C6, 0x82C7,
  //  な      に      ぬ      ね      の
  0x82C8, 0x82C9, 0x82CA, 0x82CB, 0x82CC,
  //  は      ば      ぱ      ひ      び      ぴ      ふ      ぶ      ぷ      へ      べ      ぺ      ほ      ぼ      ぽ
  0x82CD, 0x82CE, 0x82CF, 0x82D0, 0x82D1, 0x82D2, 0x82D3, 0x82D4, 0x82D5, 0x82D6, 0x82D7, 0x82D8, 0x82D9, 0x82DA, 0x82DB,
  //  ま      み      む      め      も
  0x82DC, 0x82DD, 0x82DE, 0x82DF, 0x82E0,
  //  ゃ      や      ゅ      ゆ      ょ      よ
  0x82E1, 0x82E2, 0x82E3, 0x82E4, 0x82E5, 0x82E6,
  //  ら      り      る      れ      ろ
  0x82E7, 0x82E8, 0x82E9, 0x82EA, 0x82EB,
  //  ゎ      わ      を      ん
  0x82EC, 0x82ED, 0x82F0, 0x82F1,

  //  ァ      ア      ィ      イ      ゥ      ウ      ェ      エ      ォ      オ
  0x8340, 0x8341, 0x8342, 0x8343, 0x8344, 0x8345, 0x8346, 0x8347, 0x8348, 0x8349,
  //  カ      ガ      キ      ギ      ク      グ      ケ      ゲ      コ      ゴ
  0x834A, 0x834B, 0x834C, 0x834D, 0x834E, 0x834F, 0x8350, 0x8351, 0x8352, 0x8353,
  //  サ      ザ      シ      ジ      ス      ズ      セ      ゼ      ソ      ゾ
  0x8354, 0x8355, 0x8356, 0x8357, 0x8358, 0x8359, 0x835A, 0x835B, 0x835C, 0x835D,
  //  タ      ダ      チ      ヂ      ッ      ツ      ヅ      テ      デ      ト      ド
  0x835E, 0x835F, 0x8360, 0x8361, 0x8362, 0x8363, 0x8364, 0x8365, 0x8366, 0x8367, 0x8368,
  //  ナ      ニ      ヌ      ネ      ノ
  0x8369, 0x836A, 0x836B, 0x836C, 0x836D,
  //  ハ      バ      パ      ヒ      ビ      ピ      フ      ブ      プ      ヘ      ベ      ペ      ホ      ボ      ポ
  0x836E, 0x836F, 0x8370, 0x8371, 0x8372, 0x8373, 0x8374, 0x8375, 0x8376, 0x8377, 0x8378, 0x8379, 0x837A, 0x837B, 0x837C,
  //  マ      ミ      ム      メ      モ
  0x837D, 0x837E, 0x8380, 0x8381, 0x8382,
  //  ャ      ヤ      ュ      ユ      ョ      ヨ
  0x8383, 0x8384, 0x8385, 0x8386, 0x8387, 0x8388,
  //  ラ      リ      ル      レ      ロ
  0x8389, 0x838A, 0x838B, 0x838C, 0x838D,
  //  ヮ      ワ      ヲ      ン      ヴ      ヵ      ヶ
  0x838E, 0x838F, 0x8392, 0x8393, 0x8394, 0x8395, 0x8396,

  //  sp      、      。
  0x8140, 0x8141, 0x8142,
  //   ,       .       •       :       ;       ?       !       ^       _       —       /       ~       |       '       "
  0x8143, 0x8144, 0x8145, 0x8146, 0x8147, 0x8148, 0x8149, 0x814f, 0x8151, 0x817d, 0x815e, 0x8160, 0x8162, 0x8166, 0x8168,
  //   (       )       [       ]       {       }
  0x8169, 0x816a, 0x816d, 0x816e, 0x816f, 0x8170,
  //   +       -       ×       =       <       >
  0x817b, 0x817c, 0x817e, 0x8181, 0x8183, 0x8184,
  //   ¥       $       %       #       &       *       @
  0x815F, 0x8190, 0x8193, 0x8194, 0x8195, 0x8196, 0x8197,

  //  扱      押      軍      源      個      込      指      示      取      書      詳      人      生
  0x88b5, 0x899f, 0x8c52, 0x8cb9, 0x8cc2, 0x8d9e, 0x8e77, 0x8ea6, 0x8ee6, 0x8f91, 0x8fda, 0x906c, 0x90b6,
  //  説      体      団      電      読      発      抜      閑      本      明
  0x90e0, 0x91cc, 0x9263, 0x9364, 0x93c7, 0x94ad, 0x94b2, 0x8ad5, 0x967b, 0x96be
};

// clang-format on

#define CHAR_MAP_SIZE ARRAY_COUNT(CHAR_MAP)
_Static_assert(CHAR_MAP_SIZE == ARRAY_COUNT(HEX_MAP), "SysText character maps must match");

#define SYS_TEXT_COMPONENT_CAPACITY 100
#define SYS_TEXT_BUFFER_CAPACITY 400

static SysText* st_create_with_capacity(int capacity) {
  SysText* text = calloc(sizeof(*text));
  if (!text) return NULL;

  text->chars = calloc(capacity + 1);
  if (!text->chars) {
    HSD_Free(text);
    return NULL;
  }

  text->capacity   = capacity;
  text->charsCount = 0;
  text->chars[0]   = TEXT_OP_CODE_END;
  return text;
}

SysText* st_create(void) {
  return st_create_with_capacity(SYS_TEXT_COMPONENT_CAPACITY);
}

void st_destroy(SysText* component) {
  if (!component) return;
  HSD_Free(component->chars);
  HSD_Free(component);
}

static bool st_reserve(SysText* text, int extra) {
  // Melee's allocator takes a signed byte count.
  // Always reserve one extra byte for END.
  if (!text || extra < 0 || extra > INT_MAX - 1 - text->charsCount) return false;

  const int needed = text->charsCount + extra;
  if (needed <= text->capacity) return true;

  int capacity = needed;
  if (text->capacity <= (INT_MAX - 1) / 2 && text->capacity * 2 > needed) {
    capacity = text->capacity * 2;
  }

  u8* chars = calloc(capacity + 1);
  if (!chars) return false;

  memcpy(chars, text->chars, text->charsCount + 1);
  HSD_Free(text->chars);
  text->chars    = chars;
  text->capacity = capacity;
  return true;
}

SysText* st_push(SysText* tb, int charCount, ...) {
  if (!st_reserve(tb, charCount)) return NULL;

  va_list args;
  va_start(args, charCount);
  for (int i = 0; i < charCount; i++) {
    tb->chars[tb->charsCount++] = (u8)va_arg(args, int);
  }
  va_end(args);
  tb->chars[tb->charsCount] = TEXT_OP_CODE_END;
  return tb;
}

SysText* st_color(u8 r, u8 g, u8 b) {
  return st_push(st_create(), 4, TEXT_OP_CODE_COLOR, r, g, b);
}

SysText* st_end_color(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_CLEAR_COLOR);
}

SysText* st_kern(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_KERNING);
}

SysText* st_space(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_SPACE);
}

SysText* st_end_kern(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_NO_KERNING);
}

SysText* st_left(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_LEFT_ALIGNED);
}

SysText* st_end_left(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_RESET_LEFT_ALIGN);
}

SysText* st_center(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_CENTERED);
}

SysText* st_end_center(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_RESET_CENTERED);
}

SysText* st_right(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_RIGHT_ALIGNED);
}

SysText* st_end_right(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_RESET_RIGHT_ALIGN);
}

SysText* st_fit(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_FITTING);
}

SysText* st_end_fit(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_NO_FITTING);
}

// The text stream stores 16-bit operands most significant byte first.
static SysText* st_pair(enum TEXT_OP_CODE opcode, u16 first, u16 second) {
  return st_push(st_create(), 5, (int)opcode, first >> 8, first & 0xff, second >> 8, second & 0xff);
}

SysText* st_scale(u16 x, u16 y) {
  return st_pair(TEXT_OP_CODE_SCALE, x, y);
}

SysText* st_reset_scale(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_RESET_SCALE);
}

SysText* st_offset(s16 x, s16 y) {
  return st_pair(TEXT_OP_CODE_OFFSET, (u16)x, (u16)y);
}

SysText* st_pause(u16 delay) {
  return st_push(st_create(), 3, TEXT_OP_CODE_PAUSE, delay >> 8, delay & 0xff);
}

SysText* st_type_speed(u16 per_char, u16 per_line) {
  return st_pair(TEXT_OP_CODE_TYPE_SPEED, per_char, per_line);
}

SysText* st_br(void) {
  return st_push(st_create(), 1, TEXT_OP_CODE_LINE_BREAK);
}

static SysText* st_append_character(SysText* text, int ch, bool isShiftJis) {
  for (unsigned int i = 0; i < CHAR_MAP_SIZE; i++) {
    if ((isShiftJis && HEX_MAP[i] == ch) || CHAR_MAP[i] == ch) {
      const u16 code = (u16)((TEXT_OP_CODE_COMMON_CHARACTER << 8) | i);
      return st_push(text, 2, code >> 8, code & 0xff);
    }
  }
  return st_push(text, 1, TEXT_OP_CODE_SPACE);
}

SysText* st_character(int ch, bool isShiftJis) {
  return st_append_character(st_create(), ch, isShiftJis);
}

static SysText* st_encode_text(const char* str, unsigned int maxBytes, bool isShiftJis) {
  if (!str) return NULL;
  SysText* text = st_create();
  if (!text) return NULL;

  const u8* bytes = (const u8*)str;
  for (unsigned int i = 0; i < maxBytes && bytes[i];) {
    int ch = bytes[i++];
    if (ch >= 0x81 && i < maxBytes && bytes[i]) {
      ch = (ch << 8) | bytes[i++];
    }
    if (!st_append_character(text, ch, isShiftJis)) {
      st_destroy(text);
      return NULL;
    }
  }
  return text;
}

SysText* st_build_text(const char* str, bool isShiftJis) {
  return st_encode_text(str, INT_MAX, isShiftJis);
}

SysText* st_text(const char* str) {
  return st_build_text(str, false);
}

SysText* st_sjis_text(const char* str) {
  return st_build_text(str, true);
}

SysText* st_sjis_text_n(const char* str, unsigned int maxBytes) {
  return st_encode_text(str, maxBytes, true);
}

SysText* st_build(int componentsCount, ...) {
  if (componentsCount < 0) return NULL;
  SysText* text = st_create_with_capacity(SYS_TEXT_BUFFER_CAPACITY);

  va_list args;
  va_start(args, componentsCount);
  for (int i = 0; i < componentsCount; i++) {
    SysText* component = va_arg(args, SysText*);
    if (text && (!component || !st_reserve(text, component->charsCount))) {
      // Continue consuming the remaining arguments so their buffers are released.
      st_destroy(text);
      text = NULL;
    }
    if (text) {
      memcpy(text->chars + text->charsCount, component->chars, component->charsCount);
      text->charsCount += component->charsCount;
    }
    st_destroy(component);
  }
  va_end(args);

  if (text) {
    text->chars[text->charsCount] = TEXT_OP_CODE_END;
  }

  return text;
}

#endif // GAME_SYS_TEXT_C
