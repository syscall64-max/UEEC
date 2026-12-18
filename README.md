# UEEC — Unified Executable & Ecosystem Container

UEEC is a compact, architecture-neutral binary container format for executable
code — an alternative to ELF/PE/Mach-O built around explicit, self-declared
endianness and pluggable, versioned encodings for individual structural
sections, instead of one fixed layout per platform. Each structurally
variable section carries an explicit **`design` tag**, so the same logical
data (a relocation table, an export table, ...) can be stored in more than
one wire-format, and the format can grow new section types and new encodings
without breaking existing readers.

This repository holds the format specification, the reference toolchain, and
the multi-architecture validation harness. It includes an experimental virtual machine, embedded simulation, network delivery and native compilation. A production kernel loader is not implemented.

> **Status:** early, actively developed. The format is versioned `0.x` while
> its extensibility mechanism (see [`FORMAT_SPECIFICATION.md`](FORMAT_SPECIFICATION.md))
> is still being stress-tested; expect breaking changes before `1.0`.

## Why UEEC

ELF, PE/COFF and Mach-O each fix their relocation and export/import table
layouts at the format's design time. Extending or replacing one of these
tables — to support a more compact export representation, say, or a new
relocation encoding for an emerging ISA — normally requires either a new
format version that breaks old tooling, or vendor-specific extensions bolted
on outside the spec. UEEC's `design`-tag mechanism, together with
**universal, lossless converters** between the designs of a given section,
is meant to make that kind of change routine rather than format-breaking.

See [`docs/UEEC_DESIGN.md`](docs/UEEC_DESIGN.md) for the full design
rationale and comparison with prior art.

## Research publications

See the [research catalog](research/README.md) for Papers I–V and their datasets.
The author reports publishing Paper V (UEEC-to-ELF conversion) on 2026-12-07 as a
preprint (`10.5281/zenodo.24939345`) with a dataset (`10.5281/zenodo.24941808`).
See the [Paper V record](research/paper-05/README.md) for publication links and scope.
Published experimental snapshots are distinct from the historical stage code below.
See [repository organization](docs/REPOSITORY_ORGANIZATION.md) for navigation and migration policy.

## Organized research workspace

The [ueec_v2 workspace](ueec_v2/README.md) contains the existing platform-oriented organization and Paper I evidence preserved from the research branch. It is a research generation, not a new wire-format version. The [Variant II archive](variant-II/README.md) preserves historical stages 11–14. Both coexist with the legacy stage paths for reproducibility. See the [source inventory](research/SOURCE_INVENTORY.md) for provenance and remaining imports.

## What's in this repository

The project is developed as a sequence of self-contained stages, each in
its own directory with stage-specific build or Python test instructions:

| Path | Contents |
| --- | --- |
| `FORMAT_SPECIFICATION.md` | The versioned container format spec: header, endianness, node/section model, currently defined `design` variants |
| `docs/UEEC_DESIGN.md` | Design rationale, novelty, and how UEEC compares to ELF/PE/Mach-O and prior art |
| `00_shell_code/` | Earliest prototype — minimal shell-code-style payload |
| `01_ueec_info/` | Reference reader (`ueec-info`): parses the `_GM` header, nodes, sections and name table; validated on 12 architectures |
| `02_ueec_load/` | Linux loader for a `_GM`-header UEEC file: builds one file with 12 architecture-specific CODE nodes, and a loader that selects and runs the node matching its own host, in `monolithic`, `scattered` or `hybrid` layout |
| `03_reloc/` | First RELOCATION section (`FLAT` design); its source defines 12 nodes that reference one shared DATA section, each with its own relocation |
| `04_convert/` | **Universal RELOC converter** — decode → intermediate → encode between `FLAT`, `BLOCK_4096`, `BLOCK_N`; round-trip validated on 12 architectures |
| `05_align/` | Section-granularity/alignment tooling |
| `06_extract/` | Extracts a single node out of a multi-node UEEC file into a standalone one-node file |
| `07_pe/` | The PE-style 4th RELOC design (`reloc_v4.h`) — kept separate; see `FORMAT_SPECIFICATION.md` §6.1 for why it's out of scope for the universal converter |
| `08_export/` | The three EXPORT designs (`COMPACT_GROUP`, `SIMPLE_FLAT`, `ORDINAL`) — parsers, generators, loaders |
| `09_convert_export/` | **Universal EXPORT converter** — decode → intermediate → encode between `COMPACT_GROUP` and `SIMPLE_FLAT`; round-trip validated on 12 architectures, including an executed machine-code function call through the loader |
| `10_ueec_tls_c/` | TLS selective node delivery, compact and granulated reconstruction |
| `11_multiarch_isa_dispatch/` | Architecture and ISA capability dispatch |
| `12_shared_metadata/` | Shared architecture metadata and node selection |
| `13_network_isa_dispatch/` | Network delivery with ISA-aware selection |
| `14_avr_metadata/` | AVR metadata selection, virtual Flash and GPIO simulation |
| `15_stm32_metadata/` | STM32 metadata and embedded simulation experiments |
| `16_ueec_vm/` | Experimental 16-bit virtual machine and shared sections |
| `17_ueec_bench/` | Loader benchmark harness and correctness tests |
| `18_ueec_native/` | Experimental VM-to-native load-time compilation across 12 Linux targets |
| `19_ueec_client_compile/` | Client-side compilation and offline execution |
| `20_ueec_server_compile/` | Server-side compilation and compact/granulated native delivery |
| `21_ueec2elf/` | Experimental UEEC-to-ELF conversion |
| `22_fpga_validation/` | [FPGA bitstream container integration and functional simulation](22_fpga_validation/README.md) |

## Building

Follow each stage's build or Python instructions. This example builds and
exercises the universal EXPORT converter across its architecture matrix.

```sh
cd 09_convert_export
make all
```

This builds the test-binary generator, the converter, and a loader for
every supported architecture, then exercises them (via QEMU user-mode
emulation) against the test binaries under `arch/`, in both EXPORT
designs. See each directory's own `README.md` for its specific `make`
targets (e.g. `01_ueec_info/` also has `make native` for a quick local-only
test, and `04_convert/` / `09_convert_export/` both have
`make run-all-directions` for a single-architecture round-trip check).

**Requirements:** NASM, the relevant cross-compilers (`*-linux-gnu(eabihf)-gcc`
per target architecture) and QEMU user-mode emulators (`qemu-<arch>`).
Many historical tests use static linking. Dynamic ELF experiments require compatible target loaders and libraries; consult each stage's instructions.

## Validation

Correctness is demonstrated end-to-end: working loaders execute real UEEC
binaries — including an actual machine-code function call — under QEMU on
12 CPU architectures (x86, x86-64, ARM32, ARM64, RISC-V32/64, PowerPC32/64,
SPARC32/64, LoongArch64, s390x), with byte-identical round-trip checks
(`encode(decode(x)) == x`).

A single container holding all 12 architectures at once is also validated:
`02_ueec_load/` builds one physical file with 12 architecture-specific CODE
nodes sharing one HEADER, and a loader — cross-compiled once per target —
that opens that same file and correctly selects and runs only the node
matching its own host, in each of three loading layouts (`monolithic`,
`scattered`, `hybrid`).

The current `03_reloc/03_reloc.asm` source defines 12 architecture nodes
that reference one shared DATA section. Each node defines a relocation for
that section's address in its CODE. The [design notes](docs/UEEC_DESIGN.md)
record a structural check of an 11-node container.

## Current validation and research scope

Stage 22 integrates Lattice iCE40 bitstreams and simulates logic reconstructed
from the extracted bitstreams. The [FPGA workflow](https://github.com/syscall64-max/UEEC/actions/runs/48237920950)
reported 21 successful jobs at source commit `e645884` before the merge.
The evidence covers functional simulation for the tested targets. Physical
programming and timing validation remain open. See the
[Stage 22 validation record](22_fpga_validation/VALIDATION.md).

The integrated PR #11 passed three GitHub Actions workflows at commit
`c5f070bdfd33b0bdb24cddd6683db69d2ab8b714` on 2026-11-25: nine native jobs, ten packaged cross-architecture
jobs, one source-built RV32 GCC/glibc job and thirteen extended jobs (33/33).
RV32 also passed the LLVM-based stages 18–21.
See [verification matrix](docs/TEST_MATRIX.md) for exact scope and evidence.

The research goal is to investigate whether interchangeable section designs,
shared sections and deployment-specific representations offer useful
size or execution-time trade-offs. No universal performance advantage is
claimed. Historical benchmark samples are in [results](results/README.md).

## Roadmap

Production hardening, broader instruction and ABI coverage, physical MCU
validation, kernel integration and additional accelerator architectures remain
future work. Current VM translation and ELF conversion are experimental,
not general-purpose executable translation. See the stage READMEs and
[project status](PROJECT_STATUS.md).

## License

MIT — see [`LICENSE`](LICENSE). (A future Linux kernel-module loader, in a
later stage of this project, is expected to be GPLv2, as is conventional for
kernel-space code; it is out of scope for this repository.)

## Author

George Modebadze — Tbilisi, Georgia.
