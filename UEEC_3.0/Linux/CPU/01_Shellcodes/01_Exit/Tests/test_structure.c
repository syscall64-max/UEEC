#include <assert.h>
#include <string.h>
#include "ueec.h"
#include "ueec3_structure.h"

int main(void)
{
    uint8_t b[256];
    for (unsigned e=0;e<2;++e)
        for (unsigned fmt=0;fmt<3;++fmt)
            for (unsigned cpu=0;cpu<12;++cpu)
                for (unsigned padded=0;padded<2;++padded) {
                    memset(b,0,sizeof b);
                    const unsigned w=ueec3_width(fmt);
                    const size_t pl=16, map=pl+2+w, sh=map+6;
                    const size_t code=sh+2+2*w, names=code+2+2*w;
                    const size_t meta=names+4;
                    const size_t hdr=padded?128:meta;
                    const size_t total=hdr+(padded?16:12);
                    ueec3_package_fields pkg={.user_mode=1,.program=1,
                        .machine=cpu,.system_type=2,.system=2,
                        .section_count=2,.format=fmt};
                    assert(ueec3_file_header(b,sizeof b,e,2,1,1));
                    assert(ueec3_package_header(b+8,sizeof b-8,e,&pkg));
                    assert(ueec3_package_layout(b+pl,sizeof b-pl,e,fmt,1,0,0));
                    assert(ueec3_mapping(b+map,sizeof b-map,e,0,1));
                    assert(ueec3_section_header(b+sh,sizeof b-sh,e,fmt,0,hdr,meta));
                    assert(ueec3_section_header(b+code,sizeof b-code,e,fmt,1,
                                               padded?16:12,12));
                    b[names]=1;
                    b[names+3]='T';
                    /* Inert test data only, no executable fixture. */
                    memset(b+hdr,0xa5,12);
                    assert(ueec3_validate_structure(b,total,cpu));
                    assert(!ueec3_validate_structure(b,total,(cpu+1)%12));
                    for (size_t k=0;k<total;++k)
                        assert(!ueec3_validate_structure(b,k,cpu));
                    assert(!ueec3_validate_structure(b,total+1,cpu));
                    b[pl]|=0x40;
                    assert(!ueec3_validate_structure(b,total,cpu));
                    b[pl]&=0x3f;
                    b[pl+1]=1;
                    assert(!ueec3_validate_structure(b,total,cpu));
                    b[pl+1]=0;
                    b[names+1]=1;
                    assert(!ueec3_validate_structure(b,total,cpu));
                    b[names+1]=0;
                    b[names]=0;
                    assert(!ueec3_validate_structure(b,total,cpu));
                    b[names]=1;
                    assert(ueec3_validate_structure(b,total,cpu));
                }
    return 0;
}
