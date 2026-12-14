#ifndef MEX_H_SCENE
#define MEX_H_SCENE

#include "datatypes.h"

enum MinorKind
{
    MNRKIND_TITLE = 0,
};

enum MajorKind
{
    MJRKIND_HANYUTESTCSS = 8,
};

struct SceneInfo
{
    u8 major_curr; // 0x0
    u8 major_next; // 0x1
    u8 major_prev; // 0x2
    u8 minor_curr; // 0x3
    u8 minor_next; // 0x4
    u8 minor_prev; // 0x5
};

static SceneInfo *stc_scene_info = 0x80479D30;

void Scene_ExitMinor(); // run this to cause a minor scene change, usually ran in scene think!

#endif
