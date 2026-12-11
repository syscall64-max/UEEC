/* Experimental UEEC three-node selection and same-process NVDLA adapter.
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
static uint64_t num(const unsigned char *p, unsigned n, int be) {
    uint64_t v=0;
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
    const uint32_t CPU=(1u<<27)|(2u<<20)|(2u<<18)|(10u<<10)|(1u<<5)|(1u<<3)|(1u<<2);
    const uint32_t NPU=(3u<<27)|(5u<<7);
    const char target[]="NVIDIA:NVDLA:nv_full:fp16:loadable";
    const char *wanted=getenv("UEEC_SELECT_NODE");
    const char *image_path=getenv("UEEC_SELECT_IMAGE");
    if(!wanted||!image_path) return bad("selection parameters");
    if(num(b+4,2,be)!=3||num(b+6,2,be)!=3) return bad("counts");
    uint32_t words[3]; unsigned js[3][3]={{0}}, counts[3];
    unsigned fmt=(unsigned)num(b+12,2,be);
    if(fmt!=1&&fmt!=2) return bad("section width");
    unsigned cpus=0,npus=0;
    for(unsigned i=0;i<3;i++) {
        words[i]=(uint32_t)num(b+8+6*i,4,be);
        if(num(b+12+6*i,2,be)!=fmt) return bad("mixed width");
        if(words[i]==CPU) { cpus++; counts[i]=1; }
        else if(words[i]==NPU) { npus++; counts[i]=3; }
        else return bad("node architecture");
    }
    if(cpus!=1||npus!=2) return bad("node roles");
    size_t pos=26;
    unsigned used=0,maxidx=0;
    for(unsigned i=0;i<3;i++) for(unsigned j=0;j<counts[i];j++) {
        unsigned ix=(unsigned)num(b+pos+2,4,be);
        if(num(b+pos,2,be)!=i||ix<1||ix>7) return bad("mapping");
        for(unsigned k=0;k<j;k++) if(js[i][k]==ix) return bad("duplicate local section");
        js[i][j]=ix; used|=1u<<ix; if(ix>maxidx) maxidx=ix;
        pos+=6;
    }
    unsigned count=maxidx+1;
    if((count!=6&&count!=8)||used!=((1u<<count)-2)) return bad("section closure");
    unsigned width=fmt==1?4:8;
    unsigned types[8]; size_t sizes[8], offsets[8];
    uint64_t total=0;
    if(pos+(2+2*width)*count+9>mapped_size) return bad("headers bounds");
    for(unsigned i=0;i<count;i++) {
        const unsigned char *h=b+pos;
        uint64_t sz=num(h+2,width,be);
        if(!sz||sz>mapped_size-total||num(h+2+width,width,be)!=sz) return bad("section size");
        types[i]=(unsigned)num(h,2,be);
        offsets[i]=(size_t)total; sizes[i]=(size_t)sz; total+=sz;
        pos+=2+2*width;
    }
    if(types[0]!=0||total!=mapped_size||pos+9>sizes[0]) return bad("section bounds");
    unsigned lengths[3]={b[pos],b[pos+1],b[pos+2]};
    pos+=3;
    unsigned names[3], seen=0;
    for(unsigned i=0;i<3;i++) {
        names[i]=(unsigned)num(b+pos,2,be); pos+=2;
        if(names[i]>2||(seen&(1u<<names[i]))) return bad("name index");
        seen|=1u<<names[i];
    }
    const unsigned char *np[3];
    for(unsigned i=0;i<3;i++) {
        if(!lengths[i]||lengths[i]>sizes[0]-pos) return bad("name bounds");
        np[i]=b+pos; pos+=lengths[i];
    }
    if(pos!=sizes[0]) return bad("header span");
    int selected=-1;
    for(unsigned i=0;i<3;i++) {
        unsigned name=names[i], c=js[i][0];
        if(types[c]!=1) return bad("code type");
        if(words[i]==CPU) {
            if(sizes[c]<20||memcmp(b+offsets[c],"\x7f""ELF",4)||
               b[offsets[c]+4]!=2||b[offsets[c]+5]!=1||
               num(b+offsets[c]+18,2,0)!=62) return bad("CPU ELF");
        } else {
            unsigned m=js[i][1], res=js[i][2];
            if(types[m]!=13||types[res]!=12||sizes[c]!=876880||
               sizes[m]!=18+sizeof(target)-1||sizes[res]!=797||
               memcmp(b+offsets[res],"P5",2)) return bad("NPU sections");
            const unsigned fields[9]={0,1,1,0,0x500,0,0,0,sizeof(target)-1};
            for(unsigned k=0;k<9;k++)
                if(num(b+offsets[m]+2*k,2,be)!=fields[k]) return bad("metadata");
        }
        if(strlen(wanted)==lengths[name]&&!memcmp(np[name],wanted,lengths[name])) {
            if(selected>=0) return bad("ambiguous name");
            selected=(int)i;
        }
    }
    if(selected<0) return bad("node not found");
    if(words[selected]!=NPU) return bad("incompatible architecture");
    unsigned c=js[selected][0],m=js[selected][1],res=js[selected][2];
    if(memcmp(b+offsets[m]+18,target,sizeof(target)-1)) return bad("incompatible NPU target");
    unsigned char pixels[798];
    int im=open(image_path,O_RDONLY);
    if(im<0) return bad("image open");
    size_t got=0;
    while(got<sizeof(pixels)) {
        ssize_t k=read(im,pixels+got,sizeof(pixels)-got);
        if(k<0) { close(im); return bad("image read"); }
        if(!k) break;
        got+=(size_t)k;
    }
    close(im);
    if(got!=sizes[res]||memcmp(pixels,b+offsets[res],got)) return bad("resource mismatch");
    unsigned char *code=mapping+offsets[c];
    printf("UEEC_SELECTED name=%s index=%d machine_type=5 target=%s SH%u code_index=%u resource_index=%u\n",
           wanted,selected,target,width*8,c,res);
    fflush(stdout);
    /* CLI is invoked with this same container. Compare the read buffer with
     * our mapping (the CLI has already allocated mapped_size bytes).
     * Only the known locally generated test files are supplied by the harness.
     */
    if(memcmp(original,mapping,mapped_size)) return bad("CLI buffer mismatch");
    /* Resolve the next definition without reopening an already loaded DSO. */
    load_fn real=(load_fn)dlsym(RTLD_NEXT,"_ZN5nvdla4priv7Runtime4loadEPhi");
    if(!real||real==ueec_load) return bad("runtime symbol");
    printf("UEEC_DIRECT_LOAD endian=%s offset=%zu bytes=%zu map=%p code=%p original=%p\n",
           be?"BE":"LE",offsets[c],sizes[c],(void *)mapping,(void *)code,(void *)original);
    fflush(stdout);
    bool ok=real(self,code,instance);
    printf("UEEC_DIRECT_LOAD_RETURN=%d\n",ok?1:0);
    fflush(stdout);
    /* Keep mapping alive through submit/unload; kernel frees it at exit. */
    return ok;
}
