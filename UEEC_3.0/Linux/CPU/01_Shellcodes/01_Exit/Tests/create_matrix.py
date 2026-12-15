#!/usr/bin/env python3
"""Generate an inventory of planned cases, without compiling or executing code."""
import argparse
import json
from itertools import product
from pathlib import Path

TARGETS = ("arm32", "arm64", "loongarch64", "powerpc32", "powerpc64",
           "riscv32", "riscv64", "sparc32", "sparc64", "x86", "x86-64", "s390x")
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    cases = []
    for arch, width, endian, granulation, loading in product(
            TARGETS, (16, 32, 64), ("little", "big"),
            ("compact", "granulated"), ("monolithic", "scattered", "hybrid")):
        key = f"{arch}/SH{width}/{endian}/{granulation}/{loading}"
        case = {"id": key, "architecture": arch, "section_width": width,
                "file_endian": endian, "granulation": granulation,
                "loading": loading, "packages": 1, "status": "NOT_RUN"}
        folder = args.output / key
        folder.mkdir(parents=True, exist_ok=True)
        case_path = folder / "case.json"
        try:
            with case_path.open("x") as stream:
                stream.write(json.dumps(case, indent=2) + "\n")
        except FileExistsError:
            existing = json.loads(case_path.read_text())
            if any(existing.get(k) != v for k, v in case.items() if k != "status"):
                raise ValueError(f"Existing case differs: {case_path}")
            case = existing
        cases.append(case)
    assert len(cases) == 432
    (args.output / "matrix.json").write_text(json.dumps(cases, indent=2) + "\n")
if __name__ == "__main__":
    main()
