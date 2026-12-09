import struct
import sys
from pathlib import Path

data = Path(sys.argv[1]).read_bytes()
magic = b"__CLANG_OFFLOAD_BUNDLE__"
if data.startswith(b"\x7fELF"):
    payload = data
else:
    if not data.startswith(magic) or len(data) < len(magic) + 8:
        raise ValueError("invalid bundle header")
    pos = len(magic)
    count, = struct.unpack_from("<Q", data, pos)
    pos += 8
    if not 1 <= count <= 1024:
        raise ValueError("invalid entry count")
    entries = []
    for _ in range(count):
        if pos + 24 > len(data):
            raise ValueError("truncated descriptor")
        offset, size, length = struct.unpack_from("<QQQ", data, pos)
        pos += 24
        if not 1 <= length <= 4096 or pos + length > len(data):
            raise ValueError("invalid target length")
        target = data[pos:pos+length].decode("ascii")
        pos += length
        if offset > len(data) or size > len(data)-offset:
            raise ValueError("invalid payload bounds")
        entries.append((target, offset, size))
    candidates = []
    for target, offset, size in entries:
        print("bundle entry:", target, offset, size)
        if size and offset < pos:
            raise ValueError("payload overlaps header")
        if target.startswith("hip-") and target.split("-")[-1].split(":")[0] == "gfx900":
            candidates.append(data[offset:offset+size])
    if len(candidates) != 1:
        raise ValueError("expected one gfx900 HIP image")
    payload = candidates[0]
if len(payload) < 64 or payload[:6] != b"\x7fELF\x02\x01":
    raise ValueError("expected ELF64 little-endian")
if struct.unpack_from("<H", payload, 18)[0] != 224:
    raise ValueError("not EM_AMDGPU")
Path(sys.argv[2]).write_bytes(payload)
print("PASS: AMDGPU ELF extracted:", len(payload), "bytes")
