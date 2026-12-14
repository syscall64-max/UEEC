#ifndef UEEC3_WIRE_H
#define UEEC3_WIRE_H
#include <stddef.h>
#include <stdint.h>

/* Metadata only: explicit endian encoding, independent of compiler bitfields.
 * Returns 1 on success, 0 on invalid arguments. No file or execution operations.
 */
static inline int ueec3_wire_read(const uint8_t *p, size_t n,
                                  unsigned width, unsigned endian,
                                  uint64_t *out)
{
    uint64_t v = 0;
    if (!p || !out || endian > 1 ||
        (width != 2 && width != 4 && width != 8) || n < width)
        return 0;
    for (unsigned i = 0; i < width; ++i) {
        unsigned j = endian ? width - 1 - i : i;
        v |= (uint64_t)p[j] << (8u * i);
    }
    *out = v;
    return 1;
}
static inline int ueec3_wire_write(uint8_t *p, size_t n,
                                   unsigned width, unsigned endian,
                                   uint64_t value)
{
    if (!p || endian > 1 ||
        (width != 2 && width != 4 && width != 8) || n < width)
        return 0;
    if (width < 8 && value >> (8u * width))
        return 0;
    for (unsigned i = 0; i < width; ++i) {
        unsigned j = endian ? width - 1 - i : i;
        p[j] = (uint8_t)(value >> (8u * i));
    }
    return 1;
}

/* Construct the package-layout control byte without relying on ABI layout. */
static inline int ueec3_layout_control(unsigned section, unsigned load_type,
                                       uint8_t *out)
{
    if (!out || section > 63 || load_type > 3)
        return 0;
    *out = (uint8_t)(section | (load_type << 6));
    return 1;
}
#endif
