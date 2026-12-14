#include <stdint.h>
#include "unimplemented.h"

// !!! WIP !!!

char *strcat(char *dest, const char *src) {
    char *ptr = dest;
    while (*ptr != '\0') { ptr++; }
    while ((*ptr++ = *src++) != '\0') { ; }
    return dest;
}

float copysignf(float x, float y) {
    uint32_t ux, uy;
    memcpy(&ux, &x, sizeof(ux));
    memcpy(&uy, &y, sizeof(uy));
    ux = (ux & 0x7FFFFFFFU) | (uy & 0x80000000U);
    float result;
    memcpy(&result, &ux, sizeof(result));
    return result;
}