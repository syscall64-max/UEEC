#include <assert.h>
#include "ueec3_file_spans.h"

int main(void)
{
    const uint64_t granules[] = {1, 16, 64, 512, 4096, 16384};
    uint64_t end = 0;
    for (unsigned i = 0; i < sizeof granules / sizeof granules[0]; ++i) {
        ueec3_section_span s[] = {{0, 49}, {0, 12}};
        assert(ueec3_round_size(s[0].data_size, granules[i], &s[0].section_size));
        assert(ueec3_round_size(s[1].data_size, granules[i], &s[1].section_size));
        uint64_t size = s[0].section_size + s[1].section_size;
        assert(ueec3_file_spans(0, size, s, 2, &end));
        assert(end == size);
        assert(!ueec3_file_spans(0, size - 1, s, 2, &end));
        assert(end == size);
        assert(ueec3_file_spans(8, size + 8, s, 2, &end));
        assert(end == size + 8);
        s[1].data_size = s[1].section_size + 1;
        assert(!ueec3_file_spans(0, size, s, 2, &end));
        assert(end == size + 8);
    }
    const ueec3_section_span zero = {0, 0};
    const ueec3_section_span one = {1, 1};
    assert(ueec3_file_spans(UINT64_MAX, UINT64_MAX, &zero, 1, &end));
    assert(end == UINT64_MAX);
    assert(!ueec3_file_spans(UINT64_MAX, UINT64_MAX, &one, 1, &end));
    assert(!ueec3_file_spans(0, 1, &one, 0, &end));
    assert(!ueec3_file_spans(0, 1, &one, 65, &end));
    assert(!ueec3_file_spans(2, 1, &one, 1, &end));
    assert(!ueec3_file_spans(0, 1, 0, 1, &end));
    assert(!ueec3_file_spans(0, 1, &one, 1, 0));
    assert(end == UINT64_MAX);
    return 0;
}
