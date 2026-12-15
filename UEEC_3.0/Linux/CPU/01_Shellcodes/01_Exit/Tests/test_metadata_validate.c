#include <assert.h>
#include "ueec3_metadata_validate.h"
int main(void)
{
    uint8_t b[6];
    ueec3_mapping_fields map;
    for (unsigned e=0;e<2;++e) {
        assert(ueec3_mapping(b,sizeof b,e,0,1));
        assert(ueec3_read_mapping(b,sizeof b,e,&map));
        assert(map.package==0 && map.section==1);
        for(size_t n=0;n<6;++n) assert(!ueec3_read_mapping(b,n,e,&map));
    }
    ueec3_file_fields f={0,2,1,0};
    ueec3_package_fields p={.user_mode=1,.program=1,.machine=10,
                            .system_type=2,.system=2,.section_count=2};
    ueec3_layout_fields l={1,0,0};
    ueec3_section_fields s={1,12,12};
    for(unsigned fmt=0;fmt<3;++fmt) {
        p.format=fmt;
        assert(ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
        assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,11));
    }
    for(unsigned e=0;e<2;++e) {
        f.endian=e;
        for(unsigned enc=0;enc<2;++enc) {
            p.encode=enc;
            assert(ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
            for(unsigned r=1;r<4;++r) {
                l.load_type=r;
                assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
            }
            l.load_type=0;
        }
    }
    p.encode=2;
    assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
    p.encode=0;
    f.packages=2;
    assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
    f.packages=1;
    l.section=0;
    assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
    l.section=1;
    map.section=2;
    assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
    map.section=1;
    s.data_size=13;
    assert(!ueec3_validate_exit_records(&f,&p,&l,&map,&s,10));
    return 0;
}
