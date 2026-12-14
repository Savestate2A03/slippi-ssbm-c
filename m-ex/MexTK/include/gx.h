#ifndef MEX_H_GX
#define MEX_H_GX

#include "datatypes.h"

struct GXColor
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

typedef enum GXBool
{
    GX_DISABLE,
    GX_ENABLE
} GXBool;

#endif
