#ifndef MEX_H_CSS
#define MEX_H_CSS

#include "datatypes.h"
#include "scene.h"

extern SceneInfo stc_css_scene_info;

void MainMenu_CamRotateThink(GOBJ *gobj);
void CSS_Load(void *data);
void CSS_Think(void);
void CSS_Exit(void *data);
void CSS_UpdateCSP(int ply);
void CSS_PlayFighterName(int ext_id);

#endif
