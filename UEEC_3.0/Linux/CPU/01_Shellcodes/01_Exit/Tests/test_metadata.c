#include <assert.h>
#include <string.h>
#include "ueec3_metadata.h"
int main(void)
{
    uint8_t b[18];
    const uint8_t le[] = {0x5f,0x47,0x4d,2,1,0,0,0};
    const uint8_t be[] = {0x5f,0x47,0x4d,0x82,0,1,0,0};
    assert(ueec3_file_header(b,sizeof b,0,2,1,0));
    assert(!memcmp(b,le,8));
    assert(ueec3_file_header(b,sizeof b,1,2,1,0));
    assert(!memcmp(b,be,8));
    assert(!ueec3_file_header(b,sizeof b,0,2,0,0));
    ueec3_package_fields f = {.user_mode=1,.program=1,.section_count=2};
    const uint8_t ph[] = {0x0c,0,0,0,0,4,0,0};
    assert(ueec3_package_header(b,sizeof b,0,&f));
    assert(!memcmp(b,ph,8));
    f.section_count=65;
    assert(!ueec3_package_header(b,sizeof b,0,&f));
    for(unsigned e=0;e<2;++e) {
        for(unsigned fmt=0;fmt<3;++fmt) {
            unsigned w=ueec3_width(fmt);
            uint64_t v=0;
            memset(b,0xa5,sizeof b);
            assert(ueec3_package_layout(b,sizeof b,e,fmt,1,0,0x1234));
            assert(b[0]==1 && b[1]==0 && b[2+w]==0xa5);
            assert(ueec3_wire_read(b+2,w,w,e,&v) && v==0x1234);
            assert(ueec3_section_header(b,sizeof b,e,fmt,1,12,12));
            assert(ueec3_wire_read(b+2,w,w,e,&v) && v==12);
            assert(ueec3_wire_read(b+2+w,w,w,e,&v) && v==12);
        }
    }
    assert(!ueec3_package_layout(b,sizeof b,0,0,1,0,65536));
    assert(!ueec3_section_header(b,sizeof b,0,0,1,1,2));
    assert(!ueec3_mapping(b,sizeof b,0,0,0));
    assert(ueec3_mapping(b,sizeof b,0,0,1));
    return 0;
}
