/* UEEC experimental NVDLA memory transport client.
 * Only the single-node SH32 profile of Stage 10B is accepted.
 * The NVIDIA server protocol copies the CODE buffer into runtime-process memory.
 * The original UEEC stays mapped for the duration of the request.
 */
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

static void fail(const char *s) { fprintf(stderr,"UEEC memory client: %s\n",s); exit(1); }
static uint32_t num(const unsigned char *p, unsigned n, int be) {
    uint32_t v=0;
    for(unsigned i=0;i<n;i++) v=(v<<8)|p[be?i:n-1-i];
    return v;
}
static void exact(int fd, void *buf, size_t n, int writing) {
    unsigned char *p=buf;
    while(n) {
        ssize_t k=writing?send(fd,p,n,MSG_NOSIGNAL):recv(fd,p,n,0);
        if(k<0&&errno==EINTR) continue;
        if(k<=0) fail("socket transfer");
        p+=k; n-=(size_t)k;
    }
}
static void frame(int fd,const void *p,size_t n) {
    char h[32]; int k=snprintf(h,sizeof h,"%zu\n",n);
    if(!n||k<=0||(size_t)k>=sizeof h) fail("frame length");
    exact(fd,h,(size_t)k,1); exact(fd,(void *)p,n,1);
}
static void command(int fd,const char *s) { frame(fd,s,strlen(s)); }
static size_t reply(int fd,unsigned char *p,size_t cap) {
    size_t n=0; unsigned i=0; unsigned char c;
    do {
        exact(fd,&c,1,0);
        if(c=='\n') break;
        if(c<'0'||c>'9'||++i>9) fail("reply header");
        n=n*10+c-'0';
        if(n>cap) fail("reply too large");
    } while(1);
    if(!i||!n) fail("empty reply");
    exact(fd,p,n,0); return n;
}
static void expect(int fd,const char *s) {
    unsigned char b[256]; size_t n=reply(fd,b,sizeof b);
    if(n!=strlen(s)||memcmp(b,s,n)) {
        fprintf(stderr,"Unexpected reply: %.*s\n",(int)n,b); fail(s);
    }
}
int main(int argc,char **argv) {
    if(argc!=3) fail("usage: client container.ueec result.dimg");
    int f=open(argv[1],O_RDONLY); struct stat st;
    if(f<0||fstat(f,&st)||st.st_size<100||st.st_size>16777216) fail("container size");
    size_t n=(size_t)st.st_size;
    unsigned char *b=mmap(NULL,n,PROT_READ,MAP_PRIVATE,f,0);
    close(f); if(b==MAP_FAILED) fail("mmap");
    if(memcmp(b,"_GM",3)||(b[3]&127)!=1) fail("magic");
    int be=b[3]>>7;
    if(num(b+4,2,be)!=1||num(b+6,2,be)!=1||
       num(b+8,4,be)!=((3u<<27)|(5u<<7))||num(b+12,2,be)!=1) fail("node");
    for(unsigned i=0;i<3;i++)
        if(num(b+14+6*i,2,be)||num(b+16+6*i,4,be)!=i+1) fail("mapping");
    const unsigned types[4]={0,1,13,12}; uint32_t sizes[4];
    uint64_t total=0;
    for(unsigned i=0;i<4;i++) {
        const unsigned char *p=b+32+10*i;
        sizes[i]=num(p+2,4,be);
        if(num(p,2,be)!=types[i]||!sizes[i]||num(p+6,4,be)!=sizes[i]) fail("section header");
        total+=sizes[i];
    }
    const char target[]="NVIDIA:NVDLA:nv_full:fp16:loadable";
    if(total!=n||sizes[0]!=80||sizes[1]<1||sizes[2]!=18+sizeof(target)-1||sizes[3]!=797) fail("bounds");
    if(b[72]!=5||num(b+73,2,be)||memcmp(b+75,"mnist",5)) fail("name table");
    const unsigned char *code=b+sizes[0], *md=code+sizes[1], *img=md+sizes[2];
    const unsigned fields[9]={0,1,1,0,0x500,0,0,0,sizeof(target)-1};
    for(unsigned i=0;i<9;i++) if(num(md+2*i,2,be)!=fields[i]) fail("metadata");
    if(memcmp(md+18,target,sizeof(target)-1)||memcmp(img,"P5",2)) fail("target/resource");
    struct sockaddr_in addr={0}; addr.sin_family=AF_INET; addr.sin_port=htons(6666);
    addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    int sock=-1;
    for(int i=0;i<30;i++) {
        sock=socket(AF_INET,SOCK_STREAM,0);
        if(sock>=0&&connect(sock,(struct sockaddr *)&addr,sizeof addr)==0) break;
        if(sock>=0) close(sock);
        sock=-1; sleep(1);
    }
    if(sock<0) fail("connect loopback");
    command(sock,"GET_WELCOME"); expect(sock,"Hello World!");
    command(sock,"QUERY_FLATBUF"); expect(sock,"NO");
    command(sock,"READ_FLATBUF"); frame(sock,code,sizes[1]);
    command(sock,"QUERY_FLATBUF"); expect(sock,"YES");
    printf("UEEC_MEMORY_CODE %u bytes offset %u endian %s\n",sizes[1],sizes[0],be?"BE":"LE"); fflush(stdout);
    command(sock,"RUN_IMAGE_input.pgm"); frame(sock,img,sizes[3]);
    expect(sock,"[OK] Test PASSED!");
    command(sock,"GET_NUMOUTPUTS"); expect(sock,"1");
    command(sock,"GET_OUTPUT"); frame(sock,"0",2);
    unsigned char out[4096]; size_t count=reply(sock,out,sizeof out);
    if(count!=56||memcmp(out,"DIMG",4)) fail("unexpected output");
    command(sock,"SHUTDOWN"); expect(sock,"ACK_SHUTDOWN");
    close(sock); munmap(b,n);
    FILE *fp=fopen(argv[2],"wb");
    if(!fp||fwrite(out,1,count,fp)!=count||fclose(fp)) fail("write output");
    printf("UEEC_MEMORY_RESULT %zu bytes\n",count);
    return 0;
}
