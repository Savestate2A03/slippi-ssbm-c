#ifndef MEX_H_INLINE
#define MEX_H_INLINE

#include "hsd.h"

static HSD_Pad *PadGet(int playerIndex, int padType)
{
    switch(padType) {
        case PADGET_MASTER:
            return &HSD_PadMasterStatus.pad[playerIndex];
        case PADGET_ENGINE:
            return &HSD_PadGameStatus.pad[playerIndex];
    }
    return 0;
}

#endif
