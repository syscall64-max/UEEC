from pathlib import Path
import subprocess
from multi_fpga import pack, parse, select, TARGETS

def run(*args):
    subprocess.run(args, check=True)
def build(device, package):
    stem = device
    run("yosys", "-p", f"synth_ice40 -top logic_and -json {stem}.json", "logic_and.v")
    run("nextpnr-ice40", "--"+device, "--package", package, "--json", stem+".json", "--asc", stem+".asc")
    run("icepack", stem+".asc", stem+".bin")
    return Path(stem+".bin").read_bytes()

a = build("hx8k", "ct256")
b = build("hx1k", "tq144")
assert a != b
nodes = [(b"and",TARGETS[0],100,a),(b"and",TARGETS[1],100,b)]
def reject(fn):
    try:
        fn()
    except ValueError:
        return
    raise AssertionError("invalid selection/container accepted")

for endian in ("little","big"):
    for order in (nodes, nodes[::-1]):
        blob = pack(order,endian)
        assert parse(blob)==order
        for target,code,device in ((TARGETS[0],a,"hx8k"),(TARGETS[1],b,"hx1k")):
            loaded=select(blob,target,b"and")
            assert loaded==code
            stem=f"{endian}-{device}"
            Path(stem+".bin").write_bytes(loaded)
            run("iceunpack",stem+".bin",stem+".asc")
            run("icepack",stem+".asc",stem+"-roundtrip.bin")
            assert Path(stem+"-roundtrip.bin").read_bytes()==code
        reject(lambda: select(blob,b"wrong",b"and"))
        reject(lambda: select(blob,TARGETS[0],b"missing"))
        reject(lambda: parse(blob[:-1]))
        reject(lambda: parse(b"bad"+blob[3:]))
    Path(endian+".ueec").write_bytes(pack(nodes,endian))
    assert select(pack(nodes+[(b"and",TARGETS[0],10,a)],endian),TARGETS[0],b"and")==a
    reject(lambda: select(pack(nodes+[nodes[0]],endian),TARGETS[0],b"and"))
    print(f"PASS {endian}: two real FPGA targets, both node orders, exact bytes, rejection and priority tests")
