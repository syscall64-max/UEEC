"""Experimental single-node iCE40 UEEC profile; SH32, shared MD design 1."""
import argparse
import struct
from pathlib import Path

# Provisional identifiers, scoped to this experimental profile.
MACHINE = 0  # iCE40 within FPGA class
TARGET = b"Lattice:iCE40:HX8K:CT256"
MD_TYPE = 0x300
NAME = b"logic_and"

def pack(code):
    if not code:
        raise ValueError("empty bitstream")
    e = "<"
    md = struct.pack(e+"HHH", 0, 1, 1)
    md += struct.pack(e+"HHH", 0, MD_TYPE, 0)
    md += struct.pack(e+"HHH", 0, 0, len(TARGET)) + TARGET
    prefix = b"_GM\x01" + struct.pack(e+"HH", 1, 1)
    prefix += struct.pack(e+"IH", (2<<27)|(4<<7)|(MACHINE<<10), 1)
    prefix += struct.pack(e+"HIHI", 0, 1, 0, 2)
    names = bytes([len(NAME)]) + struct.pack(e+"H", 0) + NAME
    size = len(prefix)+30+len(names)
    headers = b"".join(struct.pack(e+"HII", t, n, n) for t,n in ((0,size),(1,len(code)),(13,len(md))))
    return prefix+headers+names+code+md

def extract(blob, target):
    # Strict reader for the narrow experimental profile, not a general UEEC parser.
    if len(blob)<56 or blob[:4]!=b"_GM\x01":
        raise ValueError("invalid header")
    if struct.unpack_from("<HH",blob,4)!=(1,1):
        raise ValueError("unexpected node/name count")
    word,fmt=struct.unpack_from("<IH",blob,8)
    if word != ((2<<27)|(4<<7)|(MACHINE<<10)) or fmt!=1:
        raise ValueError("wrong target class or section width")
    if struct.unpack_from("<HIHI",blob,14)!=(0,1,0,2):
        raise ValueError("invalid section mapping")
    pos=26
    sections=[]
    for t in (0,1,13):
        kind,sz,ds=struct.unpack_from("<HII",blob,pos)
        if kind!=t or sz!=ds or sz==0:
            raise ValueError("invalid section header")
        sections.append(sz)
        pos+=10
    h,c,m=sections
    if h+c+m!=len(blob) or h!=56+3+len(NAME):
        raise ValueError("invalid section bounds")
    if blob[56:h]!=bytes([len(NAME)])+b"\x00\x00"+NAME:
        raise ValueError("invalid name table")
    md=blob[h+c:]
    if len(md)<18 or struct.unpack_from("<HHHHHHHHH",md)!=(0,1,1,0,MD_TYPE,0,0,0,len(md)-18):
        raise ValueError("invalid metadata")
    if md[18:]!=target or target!=TARGET:
        raise ValueError("FPGA target mismatch")
    return blob[h:h+c]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("mode",choices=("pack","extract"))
    p.add_argument("source",type=Path)
    p.add_argument("destination",type=Path)
    p.add_argument("--target",default=TARGET.decode())
    a=p.parse_args()
    blob=a.source.read_bytes()
    out=pack(blob) if a.mode=="pack" else extract(blob,a.target.encode())
    a.destination.write_bytes(out)
    print(a.mode, len(out), "bytes")

if __name__=="__main__":
    main()
