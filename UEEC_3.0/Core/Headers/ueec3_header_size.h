#ifndef UEEC3_HEADER_SIZE_H
#define UEEC3_HEADER_SIZE_H
#include "ueec3_size.h"

/* Compute the logical runtime metadata size. No mapping, file I/O, pointer
 * writes or execution. Table immediately follows metadata in the logical
 * representation. Any additional alignment/padding is a separate policy.
 * Output is unchanged on failure.
 */
static inline int ueec3_runtime_header_size(uint64_t metadata_bytes,
                                           unsigned section_count,
                                           unsigned pointer_bytes,
                                           uint64_t *out)
{
    uint64_t table_bytes;
    if (!out || section_count < 1 || section_count > 64 ||
        (pointer_bytes != 2 && pointer_bytes != 4 && pointer_bytes != 8))
        return 0;
    return ueec3_mul_size(section_count, pointer_bytes, &table_bytes) &&
           ueec3_add_size(metadata_bytes, table_bytes, out);
}
#endif
