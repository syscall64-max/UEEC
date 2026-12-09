import pathlib
import random
import re
import subprocess
import sys
from ueec_fpga import pack, extract, TARGET

n = int(sys.argv[1])
assert n in (1, 8, 16, 32, 64)
op = sys.argv[2] if len(sys.argv)>2 else 'and'
assert op in ('and','or','xor','not')
inputs = ('a',) if op=='not' else ('a','b')
signals = (*inputs,'y')
operator = {'and':'&','or':'|','xor':'^','not':'~'}[op]
p = pathlib.Path(f"{op}{n}")
p.mkdir(exist_ok=True)
def put(name, text):
    (p/name).write_text(text)
def run(*args):
    subprocess.run(args, cwd=p, check=True)
# Scalar port names survive the package-pin mapping from the PCF.
ports = [f"{v}{i}" for v in signals for i in range(n)]
put("design.v", "module logic_and(" + ", ".join(
    ("output wire " if x.startswith("y") else "input wire ")+x for x in ports
    ) + ");\n" + "\n".join(f"assign y{i}=~a{i};" if op=="not" else f"assign y{i}=a{i}{operator}b{i};" for i in range(n))+"\nendmodule\n")
run("yosys","-p","synth_ice40 -top logic_and -json design.json","design.v")
# nextpnr exports its assigned package pin constraints; IceStorm uses them
# to preserve the original signal names during bitstream reconstruction.
run("nextpnr-ice40","--hx8k","--package","ct256","--json","design.json","--asc","design.asc","--write","routed.json")
import json
cells=json.loads((p/"routed.json").read_text())["modules"]["top"]["cells"]
# Use nextpnr's IO BEL coordinates to map decoded ports; no inferred bit order.
mapping={}
for cell in cells.values():
    if cell["type"] != "SB_IO": continue
    bel=cell["attributes"]["NEXTPNR_BEL"]
    m=re.fullmatch(r"X(\d+)/Y(\d+)/io(\d+)",bel)
    if not m: raise ValueError(bel)
    net=cell["connections"]["PACKAGE_PIN"]
    module=json.loads((p/"routed.json").read_text())["modules"]["top"]
    for name, port in module["ports"].items():
        if port["bits"]==net:
            mapping[name]="io_"+"_".join(m.groups())
assert set(mapping)==set(ports), mapping
run("icepack","design.asc","design.bin")
code=(p/"design.bin").read_bytes()
(p/"design.ueec").write_bytes(pack(code))
loaded=extract((p/"design.ueec").read_bytes(),TARGET)
assert loaded==code
(p/"loaded.bin").write_bytes(loaded)
run("iceunpack","loaded.bin","decoded.asc")
run("icepack","decoded.asc","roundtrip.bin")
assert (p/"roundtrip.bin").read_bytes()==code
with (p/"decoded.v").open("w") as f:
    subprocess.run(["icebox_vlog","-n","logic_and","decoded.asc"],cwd=p,stdout=f,check=True)
src=(p/"decoded.v").read_text()
header=re.search(r"module\s+logic_and\s*\((.*?)\);",src,re.S).group(1)
actual=set(re.findall(r"\b(?:input|output)\s+(\w+)",header))
assert actual==set(mapping.values()), (actual,mapping)
for port in actual:
    src=re.sub(r"(?m)^[ \t]*wire[ \t]+"+re.escape(port)+r"[ \t]*;[^\n]*$","",src)
put("decoded_sim.v",src)
rng=random.Random(2026+n)
mask=(1<<n)-1
vectors=[(0,0),(0,mask),(mask,0),(mask,mask)]
for i in range(n):
    vectors.extend([(1<<i,1<<i),(1<<i,mask^(1<<i)),(mask,1<<i)])
vectors.extend((rng.getrandbits(n),rng.getrandbits(n)) for _ in range(256))
if n==1:
    vectors=[(0,0),(1,0)] if op=="not" else [(0,0),(0,1),(1,0),(1,1)]
for mode in ("reference","decoded"):
    names={x:x for x in ports} if mode=="reference" else mapping
    tb=f"module tb;\nreg [{n-1}:0] a,b;\nwire [{n-1}:0] y;\nlogic_and dut("+",".join(f".{names[v+str(i)]}({v}[{i}])" for v in signals for i in range(n))+");\ninitial begin\n"
    for a,b in vectors:
        expected = {"and":a&b,"or":a|b,"xor":a^b,"not":(~a)&mask}[op]
        tb+=f"a={n}'h{a:x}; b={n}'h{b:x}; #10; if(y !== {n}'h{expected:x}) $fatal(1,\"logic mismatch\");\n"
    tb+=f'$display("PASS {op.upper()}{n} {mode}: {len(vectors)} vectors");\n$finish;\nend\nendmodule\n'
    put(mode+"_tb.v",tb)
    run("iverilog","-g2012","-s","tb","-o",mode+".vvp","design.v" if mode=="reference" else "decoded_sim.v",mode+"_tb.v")
    run("vvp",mode+".vvp")
print(f"PASS {op.upper()}{n}: UEEC {(p/"design.ueec").stat().st_size} bytes, bitstream {len(code)} bytes")
