#ifndef MEX_H_MATH
#define MEX_H_MATH

#define M_PI (3.14159265358979323846)

// Acknowledge and allow built-in function conflicting types
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"

static inline float fabs(float v)
{
    if (v < 0)
        return -v;
    else
        return v;
}

#pragma GCC diagnostic pop

#endif
