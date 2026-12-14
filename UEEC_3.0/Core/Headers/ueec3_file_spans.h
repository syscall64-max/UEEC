#ifndef UEEC3_FILE_SPANS_H
#define UEEC3_FILE_SPANS_H
#include "ueec3_size.h"

typedef struct {
    uint64_t section_size;
    uint64_t data_size;
} ueec3_section_span;

/* Validate sequential file extents without reading or executing payloads.
 * On success end is the exclusive end of all extents.
 * On failure end remains unchanged.
 */
static inline int ueec3_file_spans(uint64_t start, uint64_t file_size,
                                  const ueec3_section_span *spans,
                                  unsigned count, uint64_t *end)
{
    uint64_t pos = start;
    if (!spans || !end || count < 1 || count > 64 || start > file_size)
        return 0;
    for (unsigned i = 0; i < count; ++i) {
        if (spans[i].data_size > spans[i].section_size ||
            spans[i].section_size > file_size - pos)
            return 0;
        pos += spans[i].section_size;
    }
    *end = pos;
    return 1;
}
#endif
