#ifndef SLIPPI_R13_H
#define SLIPPI_R13_H

#include <mex.h>

// Symbol names for R13-related access via its address in melee.link
extern u8 stc_menu_singeplyport;
extern u8 stc_slippi_online_mode;
extern int stc_slippi_is_widescreen;

extern COBJDesc* stc_css_cobjdesc;
extern struct CSSData* stc_css_minorscene;
extern u8 stc_css_hmnport;
extern u8 stc_css_exitkind;

extern TextCanvas* stc_textcanvas_first;

#endif // SLIPPI_R13_H
