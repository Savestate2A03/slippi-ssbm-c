#ifndef MEX_H_DATATYPES
#define MEX_H_DATATYPES

#include "structs.h"
#include "offsets.h"

typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
#define uint unsigned int

#define PADGET_MASTER 0
#define PADGET_ENGINE 1

typedef float Mtx[3][4];

#define true 1
#define false 0

#define R13_PTR(offset) *(void **)(R13 + offset)
#define R13_INT(offset) *(int *)(R13 + offset)
#define R13_U8(offset) *(u8 *)(R13 + offset)
#define ACCESS_U8(addr) *(u8 *)(addr)
#define ACCESS_PTR(addr) *(void **)(addr)

struct Vec2
{
    float X;
    float Y;
};

struct Vec3
{
    float X;
    float Y;
    float Z;
};

struct Vec4
{
    float X;
    float Y;
    float Z;
    float W;
};

#endif
