#include <assert.h>
#include "ueec3_header_plan.h"
int main(void)
{
    ueec3_header_plan p;
    for (unsigned count=1;count<=64;++count)
        for (unsigned width=2;width<=8;width*=2)
            for (unsigned mode=0;mode<2;++mode) {
                uint64_t g=mode?4096:1;
                assert(ueec3_plan_header(49,count,width,width,g,&p));
                assert(p.metadata_bytes==49);
                assert(p.table_offset>=49 && p.table_offset<49+width);
                assert(p.table_offset%width==0);
                assert(p.table_bytes==count*width);
                assert(p.logical_bytes==p.table_offset+p.table_bytes);
                assert(p.region_bytes>=p.logical_bytes);
                assert(p.region_bytes-p.logical_bytes<g);
                assert(p.region_bytes%g==0);
            }
    assert(ueec3_plan_header(49,2,8,8,4096,&p));
    assert(p.table_offset==56 && p.table_bytes==16);
    assert(p.logical_bytes==72 && p.region_bytes==4096);
    assert(!ueec3_plan_header(UINT64_MAX,2,8,8,1,&p));
    assert(!ueec3_plan_header(UINT64_MAX-7,2,8,1,1,&p));
    assert(!ueec3_plan_header(49,0,8,8,1,&p));
    assert(!ueec3_plan_header(49,65,8,8,1,&p));
    assert(!ueec3_plan_header(49,2,3,8,1,&p));
    assert(!ueec3_plan_header(49,2,8,0,1,&p));
    assert(!ueec3_plan_header(49,2,8,8,0,&p));
    assert(!ueec3_plan_header(0,2,8,8,1,&p));
    assert(p.logical_bytes==72 && p.region_bytes==4096);
    return 0;
}
