#ifndef MEX_H_MATH
#define MEX_H_MATH

#define M_PI (3.14159265358979323846)

inline float fabs(float v)
{
    if (v < 0)
        return -v;
    else
        return v;
}

#endif
