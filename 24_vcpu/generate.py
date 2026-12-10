import struct
def make(bits=64, endian="little", wire="little", fmt=0, status=0):
    p=lambda n,v: v.to_bytes(n,wire)
    q=lambda n,v: v.to_bytes(n,endian)
    code=q(2,0x100)+b'\x01'+q(1,status)+q(2,0x200)+b'\x05'+q(2,0)+q(bits//8,1)
    md=p(2,0)+p(2,1)+p(2,1)+p(2,0)+p(2,0x400)+p(2,0)+p(2,0)+p(2,0)+p(2,11)+bytes([1,0])+p(8,0)+bytes([bits])
    name=b'exit'
    word=(1<<2)|(1<<3)|(1<<5)|(2<<7)|(3<<27)|(endian=="big")
    prefix=b'_GM'+bytes([1+128*(wire=="big")])+p(2,1)+p(2,1)+p(4,word)+p(2,fmt)
    prefix+=b''.join(p(2,0)+p(4,i) for i in (1,2,3))
    w=(2,4,8)[fmt]
    h=len(prefix)+4*(2+2*w)+3+len(name)
    return prefix+b''.join(p(2,t)+p(w,s)+p(w,d) for t,s,d in [(0,h,h),(1,len(code),len(code)),(10,4096,0),(13,len(md),len(md))])+bytes([len(name)])+p(2,0)+name+code+bytes(4096)+md
if __name__=="__main__":
    import argparse
    from pathlib import Path
    a=argparse.ArgumentParser(); a.add_argument("output"); a.add_argument("--bits",type=int,choices=[16,32,64],default=64); a.add_argument("--endian",choices=["little","big"],default="little"); a.add_argument("--wire",choices=["little","big"],default="little"); a.add_argument("--fmt",type=int,choices=[0,1,2],default=0); a.add_argument("--status",type=int,choices=range(256),default=0)
    x=a.parse_args(); Path(x.output).write_bytes(make(x.bits,x.endian,x.wire,x.fmt,x.status))
