"""Experimental UEEC FPGA profile: SH32, shared MD design 1, exact target match."""
import struct

MACHINE = 0
WORD = (2 << 27) | (4 << 7) | (MACHINE << 10)
TARGET_KIND = 0x300
PRIORITY_KIND = 2
TARGETS = (b"Lattice:iCE40:HX8K:CT256", b"Lattice:iCE40:HX1K:TQ144")

def pack(nodes, endian="little"):
    # Each node: (name, target, priority, raw bitstream).
    if endian not in ("little", "big"):
        raise ValueError("invalid endian")
    if not 1 <= len(nodes) <= 1000:
        raise ValueError("invalid node count")
    e = "<" if endian == "little" else ">"
    names = list(dict.fromkeys(n[0] for n in nodes))
    if any(not 1 <= len(name) <= 255 for name in names):
        raise ValueError("invalid name")
    count = len(nodes)
    nh = bytearray()
    maps = bytearray()
    entries = bytearray()
    data = bytearray()
    codes = []
    def record(i, kind, value):
        entries.extend(struct.pack(e+"HHI", i, kind, len(data)))
        data.extend(value)
    for i, (name, target, priority, code) in enumerate(nodes):
        if target not in TARGETS or not code or not 0 <= priority <= 65535:
            raise ValueError("invalid node")
        nh.extend(struct.pack(e+"IH", WORD, 1))
        maps.extend(struct.pack(e+"HIHI", i, i+1, i, count+1))
        record(i, TARGET_KIND, target)
        record(i, PRIORITY_KIND, struct.pack(e+"H", priority))
        codes.append(code)
    entries.extend(struct.pack(e+"HHI", 0, 0, len(data)))
    md = struct.pack(e+"HHI", 1, 1, count*2) + entries + data
    nt = bytes(map(len,names)) + b"".join(struct.pack(e+"H", names.index(n[0])) for n in nodes) + b"".join(names)
    prefix = b"_GM" + bytes([1 | (0x80 if endian=="big" else 0)]) + struct.pack(e+"HH", count,len(names)) + nh + maps
    h = len(prefix) + (count+2)*10 + len(nt)
    desc = b"".join(struct.pack(e+"HII", t,n,n) for t,n in [(0,h)]+[(1,len(c)) for c in codes]+[(13,len(md))])
    return prefix + desc + nt + b"".join(codes) + md

def parse(blob):
    if len(blob)<8 or blob[:3]!=b"_GM" or blob[3] not in (1,129):
        raise ValueError("invalid header")
    e = ">" if blob[3]&128 else "<"
    count, nn = struct.unpack_from(e+"HH",blob,4)
    if not 1<=nn<=count<=1000:
        raise ValueError("invalid counts")
    pos=8
    def read(fmt):
        nonlocal pos
        s=struct.Struct(e+fmt)
        if pos+s.size>len(blob):
            raise ValueError("truncated structure")
        v=s.unpack_from(blob,pos)
        pos+=s.size
        return v
    for i in range(count):
        if read("IH")!=(WORD,1):
            raise ValueError("invalid FPGA node")
    for i in range(count):
        if read("HIHI")!=(i,i+1,i,count+1):
            raise ValueError("invalid mapping")
    sizes=[]
    for t in [0]+[1]*count+[13]:
        kind,sz,ds=read("HII")
        if kind!=t or sz!=ds or not sz:
            raise ValueError("invalid section")
        sizes.append(sz)
    lengths=[read("B")[0] for _ in range(nn)]
    indices=[read("H")[0] for _ in range(count)]
    if not all(lengths) or any(i>=nn for i in indices):
        raise ValueError("invalid names")
    names=[]
    for n in lengths:
        names.append(blob[pos:pos+n])
        pos+=n
    if pos!=sizes[0] or sum(sizes)!=len(blob) or len(set(names))!=nn:
        raise ValueError("invalid bounds or names")
    codes=[]
    for n in sizes[1:-1]:
        codes.append(blob[pos:pos+n])
        pos+=n
    md=blob[pos:]
    if read("HHI")!=(1,1,count*2):
        raise ValueError("invalid metadata header")
    records=[read("HHI") for _ in range(count*2+1)]
    body=blob[pos:]
    if records[-1]!=(0,0,len(body)) or records[0][2]!=0:
        raise ValueError("invalid metadata sentinel")
    result=[]
    for i in range(count):
        a,b,c=records[2*i:2*i+3]
        if a[:2]!=(i,TARGET_KIND) or b[:2]!=(i,PRIORITY_KIND) or not 0<=a[2]<b[2]<c[2]<=len(body) or c[2]-b[2]!=2:
            raise ValueError("invalid metadata record")
        target=body[a[2]:b[2]]
        if target not in TARGETS:
            raise ValueError("unknown target")
        priority=struct.unpack(e+"H",body[b[2]:c[2]])[0]
        result.append((names[indices[i]],target,priority,codes[i]))
    return result

def select(blob,target,name):
    candidates=[n for n in parse(blob) if n[1]==target and n[0]==name]
    if not candidates:
        raise ValueError("no matching FPGA node")
    best=max(n[2] for n in candidates)
    winners=[n for n in candidates if n[2]==best]
    if len(winners)!=1:
        raise ValueError("ambiguous priority")
    return winners[0][3]
