#include <assert.h>
#include "ueec3_metadata_read.h"
#include "ueec3_size.h"
int main(void)
{
    uint8_t b[18];
    uint64_t v;
    ueec3_file_fields file;
    ueec3_package_fields in={.user_mode=1,.program=1,.machine=11,
                            .system_type=2,.system=2,.section_count=2};
    ueec3_package_fields pkg;
    ueec3_layout_fields layout;
    ueec3_section_fields section;
    for(unsigned e=0;e<2;++e) {
        assert(ueec3_file_header(b,sizeof b,e,2,1,0));
        assert(ueec3_read_file_header(b,8,&file));
        assert(file.endian==e && file.packages==1 && file.names==0);
        for(size_t n=0;n<8;++n) assert(!ueec3_read_file_header(b,n,&file));
        for(unsigned f=0;f<3;++f) {
            unsigned w=ueec3_width(f);
            in.format=f;
            assert(ueec3_package_header(b,sizeof b,e,&in));
            assert(ueec3_read_package_header(b,8,e,&pkg));
            assert(pkg.machine==11 && pkg.section_count==2 && pkg.format==f);
            assert(!ueec3_read_package_header(b,7,e,&pkg));
            assert(ueec3_package_layout(b,sizeof b,e,f,1,0,0));
            assert(ueec3_read_layout(b,2+w,e,f,&layout));
            assert(layout.section==1 && layout.address==0);
            b[1]=1;
            assert(!ueec3_read_layout(b,2+w,e,f,&layout));
            assert(ueec3_section_header(b,sizeof b,e,f,1,12,12));
            assert(ueec3_read_section(b,2+2*w,e,f,&section));
            assert(section.type==1 && section.section_size==12 && section.data_size==12);
            assert(!ueec3_read_section(b,1+2*w,e,f,&section));
        }
    }
    assert(ueec3_round_size(12,4096,&v) && v==4096);
    assert(ueec3_round_size(4096,4096,&v) && v==4096);
    assert(ueec3_round_size(12,1,&v) && v==12);
    assert(!ueec3_round_size(UINT64_MAX,4096,&v));
    assert(!ueec3_round_size(12,0,&v));
    assert(!ueec3_add_size(UINT64_MAX,1,&v));
    assert(!ueec3_mul_size(UINT64_MAX,2,&v));
    return 0;
}
