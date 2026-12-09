"""Three-node simulated CPU/GPU demonstration. No native UEEC loader."""
from pathlib import Path
from itertools import permutations
import hashlib
from ueec_gpu import pack, parse, select, TARGETS

files = ("host_multi", "arithmetic.hsaco", "bitwise.hsaco")
names = (b"host_multi", b"arithmetic", b"bitwise")
payloads = [Path(p).read_bytes() for p in files]
if payloads[1] == payloads[2]:
    raise ValueError("GPU objects must differ")
nodes = [(name, TARGETS[0 if i == 0 else 1], 0, payloads[i]) for i, name in enumerate(names)]

def rejects(fn):
    try:
        fn()
    except ValueError:
        return
    raise ValueError("unexpected acceptance")

for endian in ("little", "big"):
    for order in permutations(range(3)):
        out = Path("multi-" + endian + "-" + "".join(map(str, order)))
        out.mkdir(exist_ok=True)
        blob = pack([nodes[i] for i in order], endian)
        (out / "multi.ueec").write_bytes(blob)
        if len(parse(blob)) != 3:
            raise ValueError("wrong node count")
        for i, filename in enumerate(files):
            raw = select(blob, nodes[i][1], names[i])
            if raw != payloads[i]:
                raise ValueError("selection mismatch")
            (out / filename).write_bytes(raw)
            print(out, filename, len(raw), hashlib.sha256(raw).hexdigest())
        (out / files[0]).chmod(0o755)
        rejects(lambda: select(blob, TARGETS[1], b"missing"))
        rejects(lambda: select(blob, TARGETS[0], b"arithmetic"))
        rejects(lambda: parse(blob[:-1]))
        rejects(lambda: pack([nodes[0], nodes[0], nodes[1]], endian))
        # Same name and target: two distinct payloads, priorities and tie rejection.
        low = (b"variant", TARGETS[1], 1, payloads[1])
        high = (b"variant", TARGETS[1], 2, payloads[2])
        for pair in ((low, high), (high, low)):
            variant = pack([nodes[0], *pair], endian)
            if select(variant, TARGETS[1], b"variant") != payloads[2]:
                raise ValueError("priority selection mismatch")
        tie = pack([nodes[0], low, (b"variant", TARGETS[1], 1, payloads[2])], endian)
        rejects(lambda: select(tie, TARGETS[1], b"variant"))
        print("PASS MULTI UEEC", out, "overhead", len(blob)-sum(map(len,payloads)))
