#include <assert.h>
#include <string.h>
#include "ueec3_structure.h"
#include "ueec3_header_plan.h"
#include "ueec3_size_accounting.h"
#include "ueec3_policy.h"

/* Regression of independent metadata/statistics/policy components.
 * Fixed inert marker, simulated availability; no execution or mapping. */
int main(void)
{
    unsigned cases=0;
    for(unsigned e=0;e<2;++e)
        for(unsigned fmt=0;fmt<3;++fmt)
            for(unsigned cpu=0;cpu<12;++cpu)
                for(unsigned pad=0;pad<2;++pad) {
                    uint8_t b[256]={0};
                    unsigned w=ueec3_width(fmt);
                    size_t pl=16, map=pl+2+w, sh=map+6;
                    size_t second=sh+2+2*w, names=second+2+2*w;
                    size_t meta=names+4, hdr=pad?128:meta;
                    size_t span=pad?16:12, total=hdr+span;
                    ueec3_package_fields pkg={.user_mode=1,.program=1,
                        .machine=cpu,.system_type=2,.system=2,
                        .section_count=2,.format=fmt};
                    assert(ueec3_file_header(b,sizeof b,e,2,1,1));
                    assert(ueec3_package_header(b+8,sizeof b-8,e,&pkg));
                    assert(ueec3_package_layout(b+pl,sizeof b-pl,e,fmt,1,0,0));
                    assert(ueec3_mapping(b+map,sizeof b-map,e,0,1));
                    assert(ueec3_section_header(b+sh,sizeof b-sh,e,fmt,0,hdr,meta));
                    assert(ueec3_section_header(b+second,sizeof b-second,e,fmt,1,span,12));
                    b[names]=1; b[names+3]='T';
                    memset(b+hdr,0xa5,12);
                    unsigned valid=(unsigned)ueec3_validate_structure(b,total,cpu);
                    assert(valid==1);
                    ueec3_section_fields a,d;
                    assert(ueec3_read_section(b+sh,total-sh,e,fmt,&a));
                    assert(ueec3_read_section(b+second,total-second,e,fmt,&d));
                    assert(a.data_size==meta && d.data_size==12);
                    const uint64_t physical[]={a.section_size,d.section_size};
                    const uint64_t logical[]={a.data_size,d.data_size};
                    ueec3_size_accounting x,y;
                    assert(ueec3_account_sizes(physical,2,1,&x));
                    assert(ueec3_account_sizes(logical,2,1,&y));
                    assert(x.data_bytes==total);
                    assert(x.data_bytes-y.data_bytes==(hdr-meta)+(span-12));
                    for(unsigned width=4;width<=8;width*=2) {
                        ueec3_header_plan hp;
                        assert(ueec3_plan_header(a.data_size,2,width,width,1,&hp));
                        assert(hp.metadata_bytes==a.data_size);
                        assert(hp.table_bytes==2*width);
                        assert(hp.logical_bytes==hp.table_offset+hp.table_bytes);
                        assert(hp.region_bytes==hp.logical_bytes);
                    }
                    assert(ueec3_choose_strategy(UEEC3_AUTO,valid,7)==UEEC3_MONOLITHIC);
                    assert(ueec3_choose_strategy(UEEC3_AUTO,valid,6)==UEEC3_HYBRID);
                    assert(ueec3_choose_strategy(UEEC3_AUTO,valid,4)==UEEC3_SCATTERED);
                    assert(ueec3_choose_strategy(UEEC3_MONOLITHIC,valid,6)==UEEC3_NO_STRATEGY);
                    valid=(unsigned)ueec3_validate_structure(b,total-1,cpu);
                    assert(valid==0);
                    assert(ueec3_choose_strategy(UEEC3_AUTO,valid,7)==UEEC3_NO_STRATEGY);
                    ++cases;
                }
    assert(cases==144);
    return 0;
}
