#ifndef SLIPPI_UNIMPLEMENTED_EXTRAS_H
#define SLIPPI_UNIMPLEMENTED_EXTRAS_H

#include <mex.h>

// These are functions that are not implemented in Super Smash
// Brothers Melee proper, but are used in the code. By adding
// these implementations here, it fully removes any dependency
// on compiled devkitPro system library objects.

char* strcat(char *dest, const char *src) {
    char *ptr = dest;
    while (*ptr != '\0') { ptr++; }
    while ((*ptr++ = *src++) != '\0') { ; }
    return dest;
}

float copysignf(float x, float y) {
    u32 ux, uy;
    memcpy(&ux, &x, sizeof(ux));
    memcpy(&uy, &y, sizeof(uy));
    ux = (ux & 0x7FFFFFFFU) | (uy & 0x80000000U);
    float result;
    memcpy(&result, &ux, sizeof(result));
    return result;
}

#endif // SLIPPI_UNIMPLEMENTED_EXTRAS_H