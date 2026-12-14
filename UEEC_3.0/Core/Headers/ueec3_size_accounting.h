#ifndef UEEC3_SIZE_ACCOUNTING_H
#define UEEC3_SIZE_ACCOUNTING_H
#include "ueec3_size.h"

/* Aggregate size statistics for inert test records. No addresses,
 * mapping, placement offsets, memory allocation or execution. */
typedef struct {
    uint64_t data_bytes;
    uint64_t rounded_bytes;
    uint64_t padding_bytes;
} ueec3_size_accounting;

static inline int ueec3_account_sizes(const uint64_t *sizes, unsigned count,
                                      uint64_t granule,
                                      ueec3_size_accounting *out)
{
    ueec3_size_accounting a={0};
    if (!sizes || !out || !granule || count<1 || count>64)
        return 0;
    for (unsigned i=0;i<count;++i) {
        uint64_t rounded;
        if (!ueec3_round_size(sizes[i],granule,&rounded) ||
            !ueec3_add_size(a.data_bytes,sizes[i],&a.data_bytes) ||
            !ueec3_add_size(a.rounded_bytes,rounded,&a.rounded_bytes))
            return 0;
    }
    a.padding_bytes=a.rounded_bytes-a.data_bytes;
    *out=a;
    return 1;
}
#endif
