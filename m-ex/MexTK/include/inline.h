#ifndef MEX_H_INLINE
#define MEX_H_INLINE

#include "hsd.h"

static inline int abs(int x)
{
    if (x < 0)
        return -x;
    else
        return x;
}

static HSD_Pad *PadGet(int playerIndex, int padType)
{
    HSD_Pads *pads = 0;

    // get the correct pad
    if (padType == PADGET_MASTER)
        pads = (HSD_Pads *)0x804c1fac;
    else if (padType == PADGET_ENGINE)
        pads = (HSD_Pads *)0x804c21cc;

    if (pads == 0)
        return 0;

    return (&pads->pad[playerIndex]);
}

#endif
