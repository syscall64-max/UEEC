# UEEC: Experimental Demonstration of FPGA Configuration Bitstream Support

George Modebadze

Research Preprint — 9 December 2026

DOI: https://doi.org/10.5281/zenodo.25010428

## Abstract

This technical report demonstrates existing UEEC capabilities; it does not propose a new FPGA technology, synthesis method, or configuration algorithm. The experiment investigates whether the Unified Executable & Ecosystem Container (UEEC) can encapsulate FPGA configuration bitstreams without altering their contents and select a configuration for a specified target profile. An experimental implementation was evaluated using Lattice iCE40 HX8K-CT256 and HX1K-TQ144 targets. Twenty single-node configurations implement AND, OR, XOR and NOT at widths of 1, 8, 16, 32 and 64 bits. A separate multi-node experiment combines bitstreams for the two target devices and varies container byte order and node ordering. The validation pipeline synthesizes and routes HDL, constructs bitstreams, packages and extracts them through UEEC, reconstructs Verilog from the extracted bitstreams and simulates the reconstructed logic. All 21 CI jobs succeeded, comprising 11,260 functional checks, including 5,614 reference checks and 5,646 reconstructed-logic checks. Each single-node container adds 110 bytes to a 135,100-byte bitstream. The results demonstrate byte-preserving encapsulation and functional equivalence for the tested configurations and supplied target profiles. The experiment does not establish physical FPGA programming, timing closure or general FPGA compatibility.

Keywords: executable file format; UEEC; FPGA; configuration bitstream; heterogeneous targets; reproducibility.

## 1. Introduction

FPGA configuration bitstreams represent device-specific configuration data rather than conventional processor instructions. A container intended for heterogeneous execution environments must distinguish those payloads from processor code without requiring their internal encoding to follow a common instruction set or byte order. This experiment evaluates UEEC as a packaging and selection layer, not as a synthesis tool or a replacement for FPGA vendor configuration formats.

The demonstration objectives are to establish whether an actual tool-generated bitstream can survive encapsulation and extraction byte-for-byte; whether reconstructed logic preserves the intended functionality; and whether two device-specific configurations can coexist in one container and be selected independently of structural endianness and node ordering.

## 2. Experimental UEEC profile

The experimental profile uses machine_type=4 for FPGA, provisional machine=0 for iCE40, CODE section type 1 and METADATA section type 13. Target metadata kind 0x300 contains an ASCII device/package profile. Both implementations use SH32 section descriptors. The single-node implementation uses little-endian structural fields and 16-bit metadata offsets. The multi-node implementation supports little- and big-endian structural fields, 32-bit metadata offsets, shared metadata design 1 and a 16-bit priority record (kind 2).

Each multi-node record associates a name, target, priority and opaque CODE payload. Selection matches the supplied name and target exactly, then requires a unique highest-priority candidate. Structural endianness changes encoded container integers, not the raw configuration payload. These implementations are strict research profiles, not a fully general UEEC loader. Provisional identifiers require registry review.

## 3. Experimental method

The experiments run on GitHub Actions Ubuntu 24.04 runners. The package installation log of multi-target job 148077518420 records Yosys 0.33-5build2 (upstream 0.33, git 2584903a060), nextpnr-ice40 0.6-3build5, fpga-icestorm 0~20230218gitd20a5e9-1 and Icarus Verilog 12.0-2build2. Yosys synthesizes the HDL; nextpnr-ice40 maps and routes the design for the selected target; IceStorm icepack produces the bitstream. The UEEC packer stores it in CODE, and the extractor recovers it for the requested target. The original and recovered byte sequences are compared directly. iceunpack and icepack provide a second round-trip comparison. icebox_vlog reconstructs a Verilog netlist from the recovered configuration, and Icarus Verilog simulates its behavior.

The multi-bit test obtains the routed I/O mapping from nextpnr JSON rather than assuming the reconstructed port order. Redundant wire declarations of already-declared ANSI ports are removed for simulator compatibility. For one-bit AND, the symmetry of the two inputs permits either input ordering.

For each width greater than one, the test generator uses four boundary vectors, three directed vectors per bit and 256 deterministic pseudorandom vectors. For width one, binary operations use all four input combinations and NOT uses both input values. Each single-node configuration is evaluated on the source HDL and reconstructed logic. These counts include repeated vectors; they are not a measure of unique input coverage.

The multi-node experiment constructs one-bit AND bitstreams for HX8K-CT256 and HX1K-TQ144, places both in a container, and exercises two byte orders, two node orders and two target profiles. Each of the eight resulting scenarios checks all four AND inputs on reconstructed logic. Rejection cases cover unknown target, missing name, truncated container, invalid magic and tied priorities.

## 4. Results

| Operation | Reference checks | Reconstructed checks | Total |
| --- | ---: | ---: | ---: |
| AND | 1404 | 1404 | 2808 |
| OR | 1404 | 1404 | 2808 |
| XOR | 1404 | 1404 | 2808 |
| NOT | 1402 | 1402 | 2804 |
| Multi-node AND | 0 | 32 | 32 |
| Total | 5614 | 5646 | 11260 |

All 21 CI jobs succeeded. The 20 single-node configurations each produced a 135100-byte bitstream and a 135210-byte UEEC container. The additional 110 bytes correspond to approximately 0.0814% of the original payload. This is a measured result for the specific single-node profile, not a general overhead bound.

Both device-specific bitstreams were recovered exactly in all eight multi-node scenarios, and the reconstructed AND logic passed all 32 checks. Structural rejection and priority-related cases completed successfully. However, the priority test used identical payloads for competing same-target nodes, so the evidence does not independently distinguish the selected payload in that case.

## 5. Scope and limitations

The results support treating FPGA configuration data as an opaque UEEC CODE payload, with explicit metadata for target selection. They also demonstrate that structural byte order need not affect the device-native payload. No claim is made that bitstreams are portable across devices or that UEEC replaces the device configuration interface.

The simulation tests reconstructed combinational logic, not a physical FPGA or a complete device simulator. No sequential logic, clocks, timing closure, physical pin constraints, configuration transport, electrical behavior or vendor-independent coverage was validated. The multi-bit test relies on external I/O mapping evidence. The priority test needs distinct competing bitstreams for stronger discrimination. The structural parser has not undergone comprehensive fuzzing or security auditing; byte equality against a reference does not imply intrinsic payload authentication.

## 6. Conclusion

The evaluated UEEC profiles encapsulate and recover actual iCE40 bitstreams without byte changes. Two device-specific configurations coexist in one multi-node container and are selected using supplied target metadata in both tested structural byte orders and node orders. The reconstructed logic passes the specified functional tests. Future work should expand device and logic coverage, strengthen priority testing, standardize target identifiers and validate physical configuration interfaces.

## Data and code availability

Validated source commit: e64588459b231c1da05ec785e052b188c91b6326. FPGA validation: https://github.com/syscall64-max/UEEC/actions/runs/48237920950. Main integration commit: 258789412afeb2255702ce182c175b5922ca6ad0. The 21 original artifact ZIPs and full workflow logs are archived in the fpga-evidence branch, with SHA-256 checksums: https://github.com/syscall64-max/UEEC/tree/fpga-evidence/evidence/fpga. Archival verification: https://github.com/syscall64-max/UEEC/actions/runs/48239465553.

## References and software resources

1. UEEC draft specification and implementation, https://github.com/syscall64-max/UEEC (validated commit above).
2. Yosys, https://github.com/YosysHQ/yosys.
3. nextpnr, https://github.com/YosysHQ/nextpnr.
4. Project IceStorm, https://github.com/YosysHQ/icestorm.
5. Icarus Verilog, https://github.com/steveicarus/iverilog.

Publication status: technical demonstration, version 1.0; preprint, not peer reviewed.
