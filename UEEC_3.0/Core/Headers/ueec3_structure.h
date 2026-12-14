#ifndef UEEC3_STRUCTURE_H
#define UEEC3_STRUCTURE_H
#include "ueec3_metadata_validate.h"
#include "ueec3_file_spans.h"

/* Non-executing structural check for one named package, two sections.
 * This deliberately narrow fixture profile has one nonempty name at index
 * zero. The HEADER extent starts at file byte zero and contains metadata.
 * Other name profiles and address semantics are not interpreted here.
 */
static inline int ueec3_validate_structure(const uint8_t *p, size_t n,
                                            unsigned machine)
{
    ueec3_file_fields f;
    ueec3_package_fields pkg;
    ueec3_layout_fields l;
    ueec3_mapping_fields m;
    ueec3_section_fields header, data;
    uint64_t index, end;
    if (!ueec3_read_file_header(p,n,&f) || f.packages!=1 || f.names!=1 ||
        n<16 || !ueec3_read_package_header(p+8,n-8,f.endian,&pkg) ||
        pkg.section_count!=2)
        return 0;
    unsigned w=ueec3_width(pkg.format);
    size_t pos=16;
    if (!ueec3_read_layout(p+pos,n-pos,f.endian,pkg.format,&l) ||
        l.load_type!=0)
        return 0;
    pos+=2u+w;
    if (!ueec3_read_mapping(p+pos,n-pos,f.endian,&m))
        return 0;
    pos+=6;
    if (!ueec3_read_section(p+pos,n-pos,f.endian,pkg.format,&header) ||
        header.type!=0)
        return 0;
    pos+=2u+2u*w;
    if (!ueec3_read_section(p+pos,n-pos,f.endian,pkg.format,&data) ||
        !ueec3_validate_exit_records(&f,&pkg,&l,&m,&data,machine))
        return 0;
    pos+=2u+2u*w;
    if (n-pos<3)
        return 0;
    unsigned name_len=p[pos++];
    if (!name_len || !ueec3_wire_read(p+pos,n-pos,2,f.endian,&index) || index)
        return 0;
    pos+=2;
    if (name_len>n-pos)
        return 0;
    pos+=name_len;
    if (header.data_size!=pos)
        return 0;
    const ueec3_section_span spans[]={
        {header.section_size,header.data_size},
        {data.section_size,data.data_size}
    };
    return ueec3_file_spans(0,n,spans,2,&end) && end==n;
}
#endif
