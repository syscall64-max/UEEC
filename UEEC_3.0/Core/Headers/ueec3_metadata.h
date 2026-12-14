#ifndef UEEC3_METADATA_H
#define UEEC3_METADATA_H
#include "ueec3_wire.h"

/* Explicit fields, not a packed C wire representation. */
typedef struct {
    unsigned encode, kernel_mode, user_mode, program, library, console, service;
    unsigned machine_type, machine, system_type, system;
    unsigned section_count; /* Actual count, including implicit HEADER. */
    unsigned format;
} ueec3_package_fields;

static inline unsigned ueec3_width(unsigned format)
{
    return format == 0 ? 2 : format == 1 ? 4 : format == 2 ? 8 : 0;
}

/* Draft version 2 discriminator; callers must explicitly opt into it. */
static inline int ueec3_file_header(uint8_t *p, size_t n, unsigned endian,
                                    unsigned version, unsigned packages,
                                    unsigned names)
{
    if (!p || n < 8 || endian > 1 || version != 2 ||
        packages == 0 || packages > UINT16_MAX || names > UINT16_MAX)
        return 0;
    p[0] = 0x5f; p[1] = 0x47; p[2] = 0x4d;
    p[3] = (uint8_t)(version | (endian << 7));
    return ueec3_wire_write(p + 4, n - 4, 2, endian, packages) &&
           ueec3_wire_write(p + 6, n - 6, 2, endian, names);
}

static inline int ueec3_package_header(uint8_t *p, size_t n, unsigned endian,
                                       const ueec3_package_fields *f)
{
    if (!p || n < 8 || endian > 1 || !f ||
        f->encode > 1 || f->kernel_mode > 1 || f->user_mode > 1 ||
        f->program > 1 || f->library > 1 || f->console > 1 ||
        f->service > 1 || f->machine_type > 255 || f->machine > 4095 ||
        f->system_type > 15 || f->system > 2047 ||
        f->section_count < 1 || f->section_count > 64 ||
        !ueec3_width(f->format))
        return 0;
    uint64_t v = (uint64_t)f->encode |
        ((uint64_t)f->kernel_mode << 1) | ((uint64_t)f->user_mode << 2) |
        ((uint64_t)f->program << 3) | ((uint64_t)f->library << 4) |
        ((uint64_t)f->console << 5) | ((uint64_t)f->service << 6) |
        ((uint64_t)f->machine_type << 7) | ((uint64_t)f->machine << 15) |
        ((uint64_t)f->system_type << 27) | ((uint64_t)f->system << 31) |
        ((uint64_t)(f->section_count - 1) << 42) |
        ((uint64_t)f->format << 48);
    return ueec3_wire_write(p, n, 8, endian, v);
}

/* Structural encoding only; no load-mode semantics are assigned here. */
static inline int ueec3_package_layout(uint8_t *p, size_t n, unsigned endian,
                                       unsigned format, unsigned section,
                                       unsigned load_type, uint64_t address)
{
    unsigned w = ueec3_width(format);
    uint8_t control;
    if (!p || !w || n < 2u + w || endian > 1 ||
        !ueec3_layout_control(section, load_type, &control) ||
        (w < 8 && (address >> (8u * w))))
        return 0;
    p[0] = control;
    p[1] = 0;
    return ueec3_wire_write(p + 2, n - 2, w, endian, address);
}

static inline int ueec3_mapping(uint8_t *p, size_t n, unsigned endian,
                                unsigned package, uint32_t section)
{
    if (!p || n < 6 || endian > 1 || package > UINT16_MAX || !section)
        return 0;
    return ueec3_wire_write(p, n, 2, endian, package) &&
           ueec3_wire_write(p + 2, n - 2, 4, endian, section);
}

static inline int ueec3_section_header(uint8_t *p, size_t n, unsigned endian,
                                      unsigned format, unsigned type,
                                      uint64_t section_size, uint64_t data_size)
{
    unsigned w = ueec3_width(format);
    if (!p || !w || n < 2u + 2u * w || endian > 1 ||
        type > UINT16_MAX || data_size > section_size ||
        (w < 8 && ((section_size | data_size) >> (8u * w))))
        return 0;
    return ueec3_wire_write(p, n, 2, endian, type) &&
           ueec3_wire_write(p + 2, n - 2, w, endian, section_size) &&
           ueec3_wire_write(p + 2 + w, n - 2 - w, w, endian, data_size);
}
#endif
