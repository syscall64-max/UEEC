#include <assert.h>
#include "ueec3_policy.h"

int main(void)
{
    const ueec3_strategy automatic[8]={
        UEEC3_NO_STRATEGY, UEEC3_MONOLITHIC, UEEC3_HYBRID,
        UEEC3_MONOLITHIC, UEEC3_SCATTERED, UEEC3_MONOLITHIC,
        UEEC3_HYBRID, UEEC3_MONOLITHIC
    };
    for(unsigned mask=0;mask<8;++mask) {
        assert(ueec3_choose_strategy(UEEC3_AUTO,1,mask)==automatic[mask]);
        for(unsigned mode=1;mode<=3;++mode) {
            ueec3_strategy requested=(ueec3_strategy)mode;
            ueec3_strategy expected=(mask&(1u<<(mode-1)))?requested:UEEC3_NO_STRATEGY;
            assert(ueec3_choose_strategy(requested,1,mask)==expected);
        }
        for(unsigned mode=0;mode<=4;++mode)
            assert(ueec3_choose_strategy((ueec3_strategy)mode,0,mask)==UEEC3_NO_STRATEGY);
    }
    assert(ueec3_choose_strategy(UEEC3_AUTO,2,7)==UEEC3_NO_STRATEGY);
    assert(ueec3_choose_strategy(UEEC3_AUTO,1,8)==UEEC3_NO_STRATEGY);
    assert(ueec3_choose_strategy(UEEC3_NO_STRATEGY,1,7)==UEEC3_NO_STRATEGY);
    return 0;
}
