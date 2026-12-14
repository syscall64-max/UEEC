#include <assert.h>
#include "ueec3_header_size.h"
int main(void)
{
    uint64_t n=0;
    for(unsigned count=1;count<=64;++count)
        for(unsigned width=2;width<=8;width*=2) {
            assert(ueec3_runtime_header_size(100,count,width,&n));
            assert(n==100u+count*width);
        }
    assert(ueec3_runtime_header_size(48,2,4,&n) && n==56);
    assert(ueec3_runtime_header_size(48,2,8,&n) && n==64);
    assert(!ueec3_runtime_header_size(48,0,8,&n));
    assert(!ueec3_runtime_header_size(48,65,8,&n));
    assert(!ueec3_runtime_header_size(48,2,3,&n));
    assert(!ueec3_runtime_header_size(UINT64_MAX,2,8,&n));
    assert(n==64);
    assert(!ueec3_runtime_header_size(48,2,8,0));
    return 0;
}
