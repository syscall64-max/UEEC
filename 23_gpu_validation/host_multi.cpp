#include <hip/hip_runtime.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#define HIP(call) do { std::fprintf(stderr,"BEFORE %s\n",#call); hipError_t e=(call); std::fprintf(stderr,"AFTER %s: %d\n",#call,int(e)); if(e!=hipSuccess) { std::fprintf(stderr,"%s: %s\n",#call,hipGetErrorString(e)); return 1; } } while(0)
int main(int argc,char **argv) {
    setvbuf(stdout,nullptr,_IONBF,0);
    setvbuf(stderr,nullptr,_IONBF,0);
    if(argc!=3) { std::fprintf(stderr,"usage: host_multi arithmetic.hsaco bitwise.hsaco\n"); return 2; }
    int count=0;
    HIP(hipGetDeviceCount(&count));
    if(count<1) return 3;
    HIP(hipSetDevice(0));
    hipDeviceProp_t prop{};
    HIP(hipGetDeviceProperties(&prop,0));
    std::printf("GPU: %s ISA: %s\n",prop.name,prop.gcnArchName);
    if(std::strncmp(prop.gcnArchName,"gfx900",6)!=0 || (prop.gcnArchName[6] && prop.gcnArchName[6]!=':')) return 4;
    hipModule_t modules[2];
    hipFunction_t function;
    HIP(hipModuleLoad(&modules[0],argv[1]));
    HIP(hipModuleLoad(&modules[1],argv[2]));
    const char *symbols[]={"vector_add","vector_sub","vector_mul","vector_and","vector_or","vector_xor"};
    for(unsigned op=0;op<6;++op) {
    HIP(hipModuleGetFunction(&function,modules[op/3],symbols[op]));
    for(unsigned n: {1u,64u,65u,257u,1024u}) {
        std::vector<uint32_t> a(n),b(n),out(n,0);
        for(unsigned i=0;i<n;++i) { a[i]=0xffffffffu-i*7u; b[i]=i*31u+2u; }
        uint32_t *da=nullptr,*db=nullptr,*dc=nullptr;
        size_t bytes=n*sizeof(uint32_t);
        HIP(hipMalloc(&da,bytes)); HIP(hipMalloc(&db,bytes)); HIP(hipMalloc(&dc,bytes));
        HIP(hipMemcpy(da,a.data(),bytes,hipMemcpyHostToDevice));
        HIP(hipMemcpy(db,b.data(),bytes,hipMemcpyHostToDevice));
        // Initialize with a sentinel through the independently validated copy path.
        std::vector<uint32_t> sentinel(n, 0xdeadbeefu);
        HIP(hipMemcpy(dc,sentinel.data(),bytes,hipMemcpyHostToDevice));
        void *args[]={&da,&db,&dc,&n};
        HIP(hipModuleLaunchKernel(function,(n+63)/64,1,1,64,1,1,0,nullptr,args,nullptr));
        HIP(hipDeviceSynchronize());
        HIP(hipMemcpy(out.data(),dc,bytes,hipMemcpyDeviceToHost));
        for(unsigned i=0;i<n;++i) {
            uint32_t expected=0;
            switch(op) { case 0: expected=a[i]+b[i]; break; case 1: expected=a[i]-b[i]; break; case 2: expected=a[i]*b[i]; break; case 3: expected=a[i]&b[i]; break; case 4: expected=a[i]|b[i]; break; case 5: expected=a[i]^b[i]; break; }
            if(out[i]!=expected) { std::fprintf(stderr,"mismatch %s n=%u i=%u\n",symbols[op],n,i); return 5; }
        }
        HIP(hipFree(da)); HIP(hipFree(db)); HIP(hipFree(dc));
        std::printf("PASS GPU %s n=%u\n",symbols[op],n);
    }
    }
    HIP(hipModuleUnload(modules[1]));
    HIP(hipModuleUnload(modules[0]));
    std::puts("PASS two independent GPU modules");
    return 0;
}
