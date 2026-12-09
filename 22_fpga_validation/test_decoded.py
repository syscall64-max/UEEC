import re
from pathlib import Path

src = Path("decoded.v").read_text()
header = re.search(r"module\s+logic_and\s*\((.*?)\);", src, re.S).group(1)
inputs = re.findall(r"\binput\s+(\w+)", header)
outputs = re.findall(r"\boutput\s+(\w+)", header)
assert len(inputs) == 2 and len(outputs) == 1, header
# AND is symmetric; input order is irrelevant.
tb = Path("tb.v").read_text().replace(".a(a), .b(b), .y(y)", f".{inputs[0]}(a), .{inputs[1]}(b), .{outputs[0]}(y)")
Path("decoded_tb.v").write_text(tb)
# Remove only redundant wire declarations for already declared ANSI ports.
for port in inputs + outputs:
    src = re.sub(r"(?m)^[ \t]*wire[ \t]+" + re.escape(port) + r"[ \t]*;[^\n]*$", "", src)
Path("decoded_sim.v").write_text(src)
