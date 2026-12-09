#include <hip/hip_runtime.h>
#include <cstdio>
#define HIP(call) do { fprintf(stderr,"BEFORE %s\n",#call); auto e=(call); fprintf(stderr,"AFTER %s: %d\n",#call,int(e)); if(e!=hipSuccess) return 1; } while(0)
__global__ void smoke_kernel(unsigned *p) { *p=42; }
int main() {
    setvbuf(stdout,nullptr,_IONBF,0);
    setvbuf(stderr,nullptr,_IONBF,0);
    int n=0; HIP(hipGetDeviceCount(&n)); if(n<1) return 2;
    HIP(hipSetDevice(0));
    unsigned *p=nullptr, out=0;
    HIP(hipMalloc(&p,sizeof(out)));
    fprintf(stderr,"BEFORE static kernel launch\n");
    hipLaunchKernelGGL(smoke_kernel,dim3(1),dim3(1),0,0,p);
    HIP(hipGetLastError());
    HIP(hipDeviceSynchronize());
    HIP(hipMemcpy(&out,p,sizeof(out),hipMemcpyDeviceToHost));
    HIP(hipFree(p));
    if(out!=42) return 3;
    puts("PASS static GPU smoke");
    return 0;
}
