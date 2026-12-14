#ifndef UEEC3_METADATA_READ_H
#define UEEC3_METADATA_READ_H
#include "ueec3_metadata.h"

typedef struct {
    unsigned endian, version, packages, names;
} ueec3_file_fields;

typedef struct {
    unsigned section, load_type;
    uint64_t address;
} ueec3_layout_fields;

typedef struct {
    unsigned type;
    uint64_t section_size, data_size;
} ueec3_section_fields;

static inline int ueec3_read_file_header(const uint8_t *p, size_t n,
                                         ueec3_file_fields *out)
{
    uint64_t packages, names;
    if (!p || !out || n < 8 || p[0] != 0x5f || p[1] != 0x47 ||
        p[2] != 0x4d || (p[3] & 127u) != 2)
        return 0;
    unsigned e = p[3] >> 7;
    if (!ueec3_wire_read(p+4,n-4,2,e,&packages) || !packages ||
        !ueec3_wire_read(p+6,n-6,2,e,&names))
        return 0;
    *out = (ueec3_file_fields){e,2,(unsigned)packages,(unsigned)names};
    return 1;
}
static inline int ueec3_read_package_header(const uint8_t *p,size_t n,
                                            unsigned e,ueec3_package_fields *out)
{
    uint64_t v;
    if (!out || !ueec3_wire_read(p,n,8,e,&v))
        return 0;
    ueec3_package_fields f = {
        .encode=(unsigned)(v&1), .kernel_mode=(unsigned)((v>>1)&1),
        .user_mode=(unsigned)((v>>2)&1), .program=(unsigned)((v>>3)&1),
        .library=(unsigned)((v>>4)&1), .console=(unsigned)((v>>5)&1),
        .service=(unsigned)((v>>6)&1), .machine_type=(unsigned)((v>>7)&255),
        .machine=(unsigned)((v>>15)&4095), .system_type=(unsigned)((v>>27)&15),
        .system=(unsigned)((v>>31)&2047),
        .section_count=(unsigned)((v>>42)&63)+1,
        .format=(unsigned)(v>>48)
    };
    if (!ueec3_width(f.format))
        return 0;
    *out=f;
    return 1;
}
static inline int ueec3_read_layout(const uint8_t *p,size_t n,unsigned e,
                                     unsigned fmt,ueec3_layout_fields *out)
{
    unsigned w=ueec3_width(fmt);
    uint64_t address;
    if (!p || !out || !w || n < 2u+w || p[1] ||
        !ueec3_wire_read(p+2,n-2,w,e,&address))
        return 0;
    *out=(ueec3_layout_fields){p[0]&63u,p[0]>>6,address};
    return 1;
}
static inline int ueec3_read_section(const uint8_t *p,size_t n,unsigned e,
                                      unsigned fmt,ueec3_section_fields *out)
{
    unsigned w=ueec3_width(fmt);
    uint64_t t,s,d;
    if (!p || !out || !w || n<2u+2u*w ||
        !ueec3_wire_read(p,n,2,e,&t) ||
        !ueec3_wire_read(p+2,n-2,w,e,&s) ||
        !ueec3_wire_read(p+2+w,n-2-w,w,e,&d) || d>s)
        return 0;
    *out=(ueec3_section_fields){(unsigned)t,s,d};
    return 1;
}
typedef struct {
    unsigned package;
    uint32_t section;
} ueec3_mapping_fields;

static inline int ueec3_read_mapping(const uint8_t *p,size_t n,unsigned e,
                                      ueec3_mapping_fields *out)
{
    uint64_t package,section;
    if (!p || !out || n<6 ||
        !ueec3_wire_read(p,n,2,e,&package) ||
        !ueec3_wire_read(p+2,n-2,4,e,&section) || !section)
        return 0;
    *out=(ueec3_mapping_fields){(unsigned)package,(uint32_t)section};
    return 1;
}

#endif
