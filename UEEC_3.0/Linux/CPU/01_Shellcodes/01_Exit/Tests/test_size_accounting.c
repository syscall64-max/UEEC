#include <assert.h>
#include "ueec3_size_accounting.h"

int main(void)
{
    const uint64_t granules[]={1,16,64,512,4096,16384};
    const uint64_t sizes[]={49,12,0,1};
    const uint64_t expected[]={62,96,192,1536,12288,49152};
    ueec3_size_accounting a;
    for(unsigned i=0;i<sizeof granules/sizeof granules[0];++i) {
        assert(ueec3_account_sizes(sizes,4,granules[i],&a));
        assert(a.data_bytes==62);
        assert(a.rounded_bytes==expected[i]);
        assert(a.padding_bytes==expected[i]-62);
    }
    uint64_t many[64]={0};
    for(unsigned i=0;i<64;++i) many[i]=1;
    for(unsigned n=1;n<=64;++n) {
        assert(ueec3_account_sizes(many,n,4096,&a));
        assert(a.data_bytes==n);
        assert(a.rounded_bytes==(uint64_t)n*4096);
        assert(a.padding_bytes==(uint64_t)n*4095);
    }
    const uint64_t overflow[]={UINT64_MAX,1};
    assert(!ueec3_account_sizes(overflow,2,1,&a));
    assert(!ueec3_account_sizes(overflow,1,2,&a));
    assert(!ueec3_account_sizes(many,0,1,&a));
    assert(!ueec3_account_sizes(many,65,1,&a));
    assert(!ueec3_account_sizes(many,1,0,&a));
    assert(!ueec3_account_sizes(0,1,1,&a));
    assert(!ueec3_account_sizes(many,1,1,0));
    assert(a.data_bytes==64 && a.rounded_bytes==262144);
    assert(a.padding_bytes==262080);
    return 0;
}
