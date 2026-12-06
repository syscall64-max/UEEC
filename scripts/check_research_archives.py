#!/usr/bin/env python3
"""Check the preserved published datasets without executing archived code."""
import hashlib
import io
import pathlib
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
DATA = {
    "ueec_v2/Research/Papers_02_03/Dataset/UEEC_Papers_II_III_Experimental_Data_Licensed.zip":
        "765c5f4f490f5d4fea8c9fe7ad7e38e11663ce8f6e582583ad4202c8efe4410d",
    "ueec_v2/Research/Paper_04/Dataset/UEEC_Paper_IV_Dataset_v1.0.zip":
        "760e5563f474976188d6941346d3b0d632659542268c724f85492e926490e3d8",
}

def require(ok, message):
    if not ok:
        raise RuntimeError(message)

def check_zip(raw, label, depth=0):
    require(depth <= 5, f"archive depth: {label}")
    with zipfile.ZipFile(io.BytesIO(raw)) as z:
        require(z.testzip() is None, f"CRC failure: {label}")
        names = z.namelist()
        require(len(names) == len(set(names)), f"duplicate paths: {label}")
        if "SHA256SUMS" in names:
            for line in z.read("SHA256SUMS").decode().splitlines():
                if not line.strip():
                    continue
                digest, name = line.split(maxsplit=1)
                name = name.lstrip("*")
                if name.startswith("./"):
                    name = name[2:]
                require(hashlib.sha256(z.read(name)).hexdigest() == digest,
                        f"internal SHA mismatch: {label}/{name}")
        for name in names:
            if name.lower().endswith(".zip"):
                check_zip(z.read(name), f"{label}/{name}", depth + 1)
    print(f"PASS: {label}")

for rel, expected in DATA.items():
    p = ROOT / rel
    raw = p.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == expected, f"published SHA mismatch: {rel}")
    manifest = (p.parent / "SHA256SUMS").read_text().strip().split(maxsplit=1)
    require(manifest == [expected, p.name], f"manifest mismatch: {rel}")
    check_zip(raw, p.name)
print("PASS: published dataset integrity")
