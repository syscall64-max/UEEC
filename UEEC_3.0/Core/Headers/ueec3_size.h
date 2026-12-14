#ifndef UEEC3_SIZE_H
#define UEEC3_SIZE_H
#include <stdint.h>
/* Arithmetic primitives only. No choice of on-disk granulation policy. */
static inline int ueec3_add_size(uint64_t a,uint64_t b,uint64_t *out)
{
    if (!out || b>UINT64_MAX-a) return 0;
    *out=a+b;
    return 1;
}
static inline int ueec3_mul_size(uint64_t a,uint64_t b,uint64_t *out)
{
    if (!out || (a && b>UINT64_MAX/a)) return 0;
    *out=a*b;
    return 1;
}
static inline int ueec3_round_size(uint64_t size,uint64_t granule,uint64_t *out)
{
    if (!out || !granule) return 0;
    uint64_t r=size%granule;
    return ueec3_add_size(size,r?granule-r:0,out);
}
#endif
