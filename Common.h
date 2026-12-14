#ifndef SLIPPI_COMMON_H
#define SLIPPI_COMMON_H

#include <stdbool.h>
#include <mex.h>

//#define LOCAL_TESTING

#define NULL ((void *)0)
#define spawn(X) calloc(sizeof(X))
#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

#define FRAMES_PER_SECOND 60
#define SECONDS_PER_MINUTE 60

bool GOBJ_IsAlive(GOBJ* gobj);
void JOBJ_SetAllAlpha(JOBJ *jobj, float alpha);
Text* Text_CreateTextWithGX(int SisIndex, int canvasID, u8 gx_link, u8 gx_pri);

#endif // SLIPPI_COMMON_H
