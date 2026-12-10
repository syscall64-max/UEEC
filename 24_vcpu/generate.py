import struct
def make(bits=64, endian="little", wire="little", fmt=0, status=0, message=None, address=0, length=None, fd=1, cleanup=None, design=0, reloc_fmt=0, bad_reloc=False):
    p=lambda n,v: v.to_bytes(n,wire)
    q=lambda n,v: v.to_bytes(n,endian)
    code=q(2,0x100)+b'\x01'+q(1,status)+q(2,0x200)+b'\x05'+q(2,0)+q(bits//8,1)
    writing=message is not None
    if writing:
        aw=bits//8
        push={16:0x101,32:0x102,64:0x103}[bits]
        arg=lambda x:q(2,push)+b'\x01'+q(aw,x)
        code=arg(len(message) if length is None else length)+arg(address)+q(2,0x100)+b'\x01'+q(1,fd)+q(2,0x200)+b'\x05'+q(2,1)+q(aw,2*aw+1 if cleanup is None else cleanup)+code
    reloc=b''
    if writing:
        rw=2<<reloc_fmt
        offset=6+aw
        typ={16:2,32:0,64:1}[bits]
        reloc=p(2,reloc_fmt)+p(2,design)+p(2,1|(4<<5))+p(rw,1)
        if design:
            base=0 if design==1 else 3
            reloc+=p(rw,base)+p(rw,1)
            offset-=base
        ew=rw if design else 2
        reloc+=p(ew,(typ<<((ew*8)-4))|(offset+int(bad_reloc)))
    md=p(2,0)+p(2,1)+p(2,1)+p(2,0)+p(2,0x400)+p(2,0)+p(2,0)+p(2,0)+p(2,11)+bytes([1,2 if writing else 0])+p(8,0)+bytes([bits])
    name=b'wrte' if writing else b'exit'
    word=(1<<2)|(1<<3)|(1<<5)|(2<<7)|((5 if writing else 3)<<27)|(endian=="big")
    prefix=b'_GM'+bytes([1+128*(wire=="big")])+p(2,1)+p(2,1)+p(4,word)+p(2,fmt)
    prefix+=b''.join(p(2,0)+p(4,i) for i in range(1,6 if writing else 4))
    w=(2,4,8)[fmt]
    h=len(prefix)+(6 if writing else 4)*(2+2*w)+3+len(name)
    return prefix+b''.join(p(2,t)+p(w,s)+p(w,d) for t,s,d in ([(0,h,h),(1,len(code),len(code)),(10,4096,0),(13,len(md),len(md))]+([(4,len(message),len(message)),(5,len(reloc),len(reloc))] if writing else [])))+bytes([len(name)])+p(2,0)+name+code+bytes(4096)+md+(message+reloc if writing else b'')
if __name__=="__main__":
    import argparse
    from pathlib import Path
    a=argparse.ArgumentParser(); a.add_argument("output"); a.add_argument("--bits",type=int,choices=[16,32,64],default=64); a.add_argument("--endian",choices=["little","big"],default="little"); a.add_argument("--wire",choices=["little","big"],default="little"); a.add_argument("--fmt",type=int,choices=[0,1,2],default=0); a.add_argument("--status",type=int,choices=range(256),default=0)
    a.add_argument("--message"); a.add_argument("--design",type=int,choices=range(3),default=0); x=a.parse_args(); Path(x.output).write_bytes(make(x.bits,x.endian,x.wire,x.fmt,x.status,None if x.message is None else x.message.encode('utf-8'),design=x.design))
