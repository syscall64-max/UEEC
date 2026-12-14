#ifndef UEEC3_HEADER_PLAN_H
#define UEEC3_HEADER_PLAN_H
#include "ueec3_header_size.h"

typedef struct {
    uint64_t metadata_bytes;
    uint64_t table_offset;
    uint64_t table_bytes;
    uint64_t logical_bytes;
    uint64_t region_bytes;
} ueec3_header_plan;

/* Pure arithmetic for a runtime region. Alignment and granule are explicit
 * caller parameters, not new wire-format rules. Granule 1 means no rounding.
 * The table starts after metadata and alignment padding; region padding
 * follows the table. No memory allocation or execution is performed.
 * Output remains unchanged on error.
 */
static inline int ueec3_plan_header(uint64_t metadata_bytes,
                                    unsigned section_count,
                                    unsigned pointer_bytes,
                                    uint64_t table_alignment,
                                    uint64_t region_granule,
                                    ueec3_header_plan *out)
{
    ueec3_header_plan p = {0};
    if (!out || !metadata_bytes || !table_alignment || !region_granule ||
        section_count < 1 || section_count > 64 ||
        (pointer_bytes != 2 && pointer_bytes != 4 && pointer_bytes != 8))
        return 0;
    p.metadata_bytes = metadata_bytes;
    if (!ueec3_round_size(metadata_bytes, table_alignment, &p.table_offset) ||
        !ueec3_mul_size(section_count, pointer_bytes, &p.table_bytes) ||
        !ueec3_add_size(p.table_offset, p.table_bytes, &p.logical_bytes) ||
        !ueec3_round_size(p.logical_bytes, region_granule, &p.region_bytes))
        return 0;
    *out = p;
    return 1;
}
#endif
