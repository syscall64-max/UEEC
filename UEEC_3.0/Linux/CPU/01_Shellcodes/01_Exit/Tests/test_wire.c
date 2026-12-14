#include <assert.h>
#include "ueec3_wire.h"

int main(void)
{
    uint8_t b[8] = {0};
    uint64_t value = 0;
    uint8_t c = 0;
    assert(ueec3_wire_write(b, sizeof b, 2, 0, 0x1234));
    assert(b[0] == 0x34 && b[1] == 0x12);
    assert(ueec3_wire_read(b, sizeof b, 2, 0, &value) && value == 0x1234);
    assert(ueec3_wire_write(b, sizeof b, 2, 1, 0x1234));
    assert(b[0] == 0x12 && b[1] == 0x34);
    assert(ueec3_wire_read(b, sizeof b, 2, 1, &value) && value == 0x1234);
    for (unsigned w = 2; w <= 8; w *= 2) {
        uint64_t max = UINT64_MAX >> ((8u - w) * 8u);
        for (unsigned e = 0; e < 2; ++e) {
            assert(ueec3_wire_write(b, sizeof b, w, e, max));
            assert(ueec3_wire_read(b, sizeof b, w, e, &value) && value == max);
        }
    }
    assert(!ueec3_wire_write(b, 2, 2, 0, 65536));
    assert(!ueec3_wire_read(b, 1, 2, 0, &value));
    assert(!ueec3_wire_read(b, 8, 3, 0, &value));
    assert(!ueec3_wire_write(b, 8, 8, 2, 0));
    assert(ueec3_layout_control(63, 3, &c) && c == 255);
    assert(!ueec3_layout_control(64, 0, &c));
    return 0;
}
