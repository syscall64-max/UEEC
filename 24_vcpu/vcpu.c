#include "../დოკუმენტები/ueec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { const uint8_t *p; size_t n,i; int be, bad; } Reader;
static uint64_t get(Reader *r,unsigned w){
    uint64_t x=0;
    if(w>8 || w>r->n-r->i){r->bad=1;return 0;}
    for(unsigned j=0;j<w;j++){unsigned k=r->be?w-1-j:j; x|=(uint64_t)r->p[r->i+j]<<(8*k);}
    r->i+=w;return x;
}
static int fail(void){fputs("vCPU: rejected\n",stderr);return 125;}
typedef struct {uint16_t op;uint64_t a,b;} Ins;
static int run(const uint8_t *f,size_t n,int layout){
    Reader r={f,n,0,0,0}; if(n<8||memcmp(f,"_GM",3))return fail();
    r.i=3;unsigned v=(unsigned)get(&r,1);r.be=(int)(v>>7);if((v&127)!=1||get(&r,2)!=1||get(&r,2)!=1)return fail();
    uint32_t node=(uint32_t)get(&r,4);unsigned fmt=(unsigned)get(&r,2);
    uint32_t expected=(1u<<2)|(1u<<3)|(1u<<5)|((uint32_t)UEEC_MACHINE_TYPE_VM<<7)|(3u<<27);
    if((node&~1u)!=expected||fmt>2)return fail();
    for(unsigned i=1;i<=3;i++)if(get(&r,2)!=0||get(&r,4)!=i)return fail();
    unsigned w=2u<<fmt;uint64_t s[4],d[4];unsigned types[]={UEEC_SECTION_HEADER,UEEC_SECTION_CODE,UEEC_SECTION_STACK,UEEC_SECTION_METADATA};
    for(unsigned i=0;i<4;i++){if(get(&r,2)!=types[i])return fail();s[i]=get(&r,w);d[i]=get(&r,w);if(d[i]>s[i]||s[i]>n)return fail();}
    unsigned len=(unsigned)get(&r,1);if(get(&r,2)!=0||len!=4||r.bad||r.n-r.i<len||memcmp(f+r.i,"exit",4))return fail();r.i+=len;
    if(s[0]!=r.i||d[0]!=s[0]||s[1]!=d[1]||s[1]>64||s[2]!=4096||d[2]!=0||s[3]!=29||d[3]!=29)return fail();
    size_t off[4]={0};for(unsigned i=1;i<4;i++){if(s[i-1]>n-off[i-1])return fail();off[i]=off[i-1]+(size_t)s[i-1];}if(s[3]!=n-off[3])return fail();
    Reader m={f+off[3],29,0,r.be,0};
    if(get(&m,2)!=0||get(&m,2)!=1||get(&m,2)!=1||get(&m,2)!=0||get(&m,2)!=0x400||get(&m,2)!=0||get(&m,2)!=0||get(&m,2)!=0||get(&m,2)!=11||get(&m,1)!=1||get(&m,1)!=0||get(&m,8)!=0)return fail();
    unsigned bits=(unsigned)get(&m,1);if(m.bad||(bits!=16&&bits!=32&&bits!=64))return fail();
    for(size_t i=0;i<4096;i++)if(f[off[2]+i])return fail();
    uint8_t *h=NULL,*c=NULL,*st=NULL,*block=NULL;size_t hs=(size_t)s[0],cs=(size_t)s[1];
    if(layout==0){block=calloc(1,hs+cs+4096);if(block){h=block;c=h+hs;st=c+cs;}}
    else if(layout==1){h=malloc(hs);c=malloc(cs?cs:1);st=calloc(1,4096);}
    else{h=malloc(hs);block=calloc(1,cs+4096);if(block){c=block;st=c+cs;}}
    int rc=125;
    if(!h||!c||!st)goto out;
    memcpy(h,f,hs);memcpy(c,f+off[1],cs);
    Reader b={c,cs,0,(int)(node&1),0};Ins ins[32];size_t count=0;
    while(b.i<b.n){
        if(count==32)goto out;
        Ins x={0,0,0};x.op=(uint16_t)get(&b,2);unsigned mode=(unsigned)get(&b,1);
        if(x.op>=0x100&&x.op<=0x103){unsigned width=1u<<(x.op-0x100);if(mode!=1||width>bits/8)goto out;x.a=get(&b,width);}
        else if(x.op==0x200){if(mode!=5)goto out;x.a=get(&b,2);x.b=get(&b,bits/8);}
        else goto out;
        if(b.bad)goto out;
        ins[count++]=x;
    }
    if(count!=2||ins[0].op!=0x100||ins[1].op!=0x200||ins[1].a!=0||ins[1].b!=1)goto out;
    size_t sp=4096;st[--sp]=(uint8_t)ins[0].a;
    rc=st[sp];sp++;if(sp!=4096)rc=125;
    else fprintf(stderr,"vCPU: exit %d\n",rc);
out:
    if(layout==0)free(block);else if(layout==1){free(h);free(c);free(st);}else{free(h);free(block);}
    return rc==125?125:rc;
}
int main(int argc,char **argv){
    if(argc!=3)return fail();
    int layout=!strcmp(argv[1],"monolithic")?0:!strcmp(argv[1],"scattered")?1:!strcmp(argv[1],"hybrid")?2:-1;if(layout<0)return fail();
    FILE *fp=fopen(argv[2],"rb");if(!fp)return fail();
    uint8_t f[8192];size_t n=fread(f,1,sizeof f,fp);int bad=ferror(fp)||!feof(fp);fclose(fp);if(bad)return fail();
    return run(f,n,layout);
}
