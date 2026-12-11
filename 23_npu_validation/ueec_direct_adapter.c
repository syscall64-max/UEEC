/* Experimental UEEC -> NVDLA same-process adapter.
 * For the pinned AArch64 libnvdla_runtime.so only.
 * Uses the existing NVIDIA CLI for tensor preprocessing and submission.
 * No claim of a general loader, untrusted payload support, or device zero-copy.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static unsigned char *mapping;
static size_t mapped_size;
static uint32_t num(const unsigned char *p, unsigned n, int be) {
    uint32_t v=0;
    for(unsigned i=0;i<n;i++) v=(v<<8)|p[be?i:n-1-i];
    return v;
}
static bool bad(const char *reason) {
    fprintf(stderr,"UEEC_DIRECT_REJECT: %s\n",reason);
    return false;
}

/* Itanium C++ ABI name verified against Stage 10A binary.
 * Runtime::load(unsigned char*, int): implicit this followed by arguments.
 */
typedef bool (*load_fn)(void *, unsigned char *, int);
__attribute__((visibility("default")))
bool ueec_load(void *self,unsigned char *original,int instance)
    __asm__("_ZN5nvdla4priv7Runtime4loadEPhi");
bool ueec_load(void *self,unsigned char *original,int instance) {
    const char *path=getenv("UEEC_DIRECT_CONTAINER");
    if(!path||!self||!original||mapping) return bad("unexpected call");
    int f=open(path,O_RDONLY);
    if(f<0) return bad("open");
    off_t end=lseek(f,0,SEEK_END);
    if(end<100||end>16777216) { close(f); return bad("file length"); }
    mapped_size=(size_t)end;
    void *p=mmap(NULL,mapped_size,PROT_READ|PROT_WRITE,MAP_PRIVATE,f,0);
    close(f);
    if(p==MAP_FAILED) return bad("mmap");
    mapping=p;
    const unsigned char *b=mapping;
    if(memcmp(b,"_GM",3)||(b[3]&127)!=1) return bad("file header");
    int be=b[3]>>7;
    if(num(b+4,2,be)!=1||num(b+6,2,be)!=1||
       num(b+8,4,be)!=((3u<<27)|(5u<<7))||num(b+12,2,be)!=1) return bad("node");
    for(unsigned i=0;i<3;i++)
        if(num(b+14+6*i,2,be)||num(b+16+6*i,4,be)!=i+1) return bad("mapping");
    const unsigned types[4]={0,1,13,12}; uint32_t sizes[4];
    uint64_t total=0;
    for(unsigned i=0;i<4;i++) {
        const unsigned char *h=b+32+10*i;
        sizes[i]=num(h+2,4,be);
        if(num(h,2,be)!=types[i]||!sizes[i]||num(h+6,4,be)!=sizes[i]) return bad("section header");
        total+=sizes[i];
    }
    const char target[]="NVIDIA:NVDLA:nv_full:fp16:loadable";
    if(total!=mapped_size||sizes[0]!=80||sizes[1]!=876880||
       sizes[2]!=18+sizeof(target)-1||sizes[3]!=797) return bad("bounds");
    if(b[72]!=5||num(b+73,2,be)||memcmp(b+75,"mnist",5)) return bad("name table");
    unsigned char *code=mapping+sizes[0];
    const unsigned char *md=code+sizes[1], *img=md+sizes[2];
    const unsigned fields[9]={0,1,1,0,0x500,0,0,0,sizeof(target)-1};
    for(unsigned i=0;i<9;i++) if(num(md+2*i,2,be)!=fields[i]) return bad("metadata");
    if(memcmp(md+18,target,sizeof(target)-1)||memcmp(img,"P5",2)) return bad("target/resource");
    /* CLI is invoked with this same container. Compare the read buffer with
     * our mapping (the CLI has already allocated mapped_size bytes).
     * Only the known locally generated test files are supplied by the harness.
     */
    if(memcmp(original,mapping,mapped_size)) return bad("CLI buffer mismatch");
    void *handle=dlopen("libnvdla_runtime.so",RTLD_NOW|RTLD_NOLOAD);
    if(!handle) return bad("runtime handle");
    load_fn real=(load_fn)dlsym(handle,"_ZN5nvdla4priv7Runtime4loadEPhi");
    if(!real||real==ueec_load) { dlclose(handle); return bad("runtime symbol"); }
    printf("UEEC_DIRECT_LOAD endian=%s offset=%u bytes=%u map=%p code=%p original=%p\n",
           be?"BE":"LE",sizes[0],sizes[1],(void *)mapping,(void *)code,(void *)original);
    fflush(stdout);
    bool ok=real(self,code,instance);
    printf("UEEC_DIRECT_LOAD_RETURN=%d\n",ok?1:0);
    fflush(stdout);
    dlclose(handle);
    /* Keep mapping alive through submit/unload; kernel frees it at exit. */
    return ok;
}
