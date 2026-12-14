#ifndef MEX_H_HSD
#define MEX_H_HSD

#include "datatypes.h"
#include "gx.h"

#define PAD_BUTTON_DPAD_LEFT 0x1
#define PAD_BUTTON_DPAD_RIGHT 0x2
#define PAD_BUTTON_DPAD_DOWN 0x4
#define PAD_BUTTON_DPAD_UP 0x8
#define PAD_BUTTON_B 0x200

#define HSD_BUTTON_DPAD_LEFT 0x0001
#define HSD_BUTTON_DPAD_RIGHT 0x0002
#define HSD_BUTTON_DPAD_DOWN 0x0004
#define HSD_BUTTON_DPAD_UP 0x0008
#define HSD_BUTTON_A 0x0100
#define HSD_BUTTON_B 0x0200
#define HSD_BUTTON_X 0x0400
#define HSD_BUTTON_Y 0x0800
#define HSD_BUTTON_START 0x1000
#define HSD_BUTTON_UP 0x10000
#define HSD_BUTTON_DOWN 0x20000
#define HSD_BUTTON_LEFT 0x40000
#define HSD_BUTTON_RIGHT 0x80000

struct HSD_Material
{
    GXColor ambient;
    GXColor diffuse;
    GXColor specular;
    float alpha;
    float shininess;
};

struct HSD_Pad
{
    int held;            // 0x0
    int heldPrev;        // 0x4
    int down;            // 0x8
    int rapidFire;       // 0xc
    int up;              // 0x10
    int rapidTimer;      // 0x14
    s8 stickX;           // 0x18
    s8 stickY;           // 0x19
    s8 substickX;        // 0x1a
    s8 substickY;        // 0x1b
    u8 triggerLeft;      // 0x1c
    u8 triggerRight;     // 0x1d
    float fstickX;       // 0x20
    float fstickY;       // 0x24
    float fsubstickX;    // 0x28
    float fsubstickY;    // 0x2c
    float ftriggerLeft;  // 0x30
    float ftriggerRight; // 0x34
    float x38;           // 0x38
    float x3c;           // 0x3c
    u8 x40;              // 0x40
    s8 status;           // 0x41   0 = plugged, -1 = unplugged
};

struct HSD_Pads
{
    HSD_Pad pad[4];
};

extern HSD_Pads HSD_PadMasterStatus;
extern HSD_Pads HSD_PadGameStatus;

HSD_Archive *Archive_LoadFile(char *filename);
void *Archive_GetPublicAddress(HSD_Archive *archive, char *symbol);
int HSD_Randi(int max);
void *HSD_MemAlloc(int size);
void HSD_Free(void *ptr);
u64 Pad_GetDown(int pad);
u64 Pad_GetRapidHeld(int pad);

#endif
