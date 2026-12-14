#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "ueec3_structure.h"

/* Fixed synthetic metadata fixture, not an executable generator.
 * The payload is a constant test marker, never supplied by callers.
 * tmpfile is automatically removed when closed or the process exits.
 */
static void fixture(unsigned endian, unsigned fmt, unsigned cpu, unsigned padded)
{
    uint8_t b[256]={0}, actual[256]={0};
    unsigned w=ueec3_width(fmt);
    size_t pl=16, map=pl+2+w, sh=map+6, second=sh+2+2*w;
    size_t names=second+2+2*w, meta=names+4;
    size_t hdr=padded?128:meta, span=padded?16:12, total=hdr+span;
    ueec3_package_fields pkg={.user_mode=1,.program=1,.machine=cpu,
        .system_type=2,.system=2,.section_count=2,.format=fmt};
    assert(ueec3_file_header(b,sizeof b,endian,2,1,1));
    assert(ueec3_package_header(b+8,sizeof b-8,endian,&pkg));
    assert(ueec3_package_layout(b+pl,sizeof b-pl,endian,fmt,1,0,0));
    assert(ueec3_mapping(b+map,sizeof b-map,endian,0,1));
    assert(ueec3_section_header(b+sh,sizeof b-sh,endian,fmt,0,hdr,meta));
    assert(ueec3_section_header(b+second,sizeof b-second,endian,fmt,1,span,12));
    b[names]=1;
    b[names+3]='T';
    memset(b+hdr,0xa5,12);
    FILE *f=tmpfile();
    assert(f);
    assert(fwrite(b,1,total,f)==total);
    assert(fflush(f)==0);
    assert(fseek(f,0,SEEK_SET)==0);
    assert(fread(actual,1,total,f)==total);
    assert(fgetc(f)==EOF && feof(f) && !ferror(f));
    assert(fclose(f)==0);
    assert(memcmp(b,actual,total)==0);
    assert(ueec3_validate_structure(actual,total,cpu));
    for(size_t i=meta;i<hdr;++i) assert(actual[i]==0);
    for(size_t i=hdr;i<hdr+12;++i) assert(actual[i]==0xa5);
    for(size_t i=hdr+12;i<total;++i) assert(actual[i]==0);
}
int main(void)
{
    unsigned count=0;
    for(unsigned e=0;e<2;++e)
        for(unsigned fmt=0;fmt<3;++fmt)
            for(unsigned cpu=0;cpu<12;++cpu)
                for(unsigned pad=0;pad<2;++pad) {
                    fixture(e,fmt,cpu,pad);
                    ++count;
                }
    assert(count==144);
    return 0;
}
