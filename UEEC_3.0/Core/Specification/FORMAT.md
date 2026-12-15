# UEEC 3.0 — draft wire organization

Status: design checkpoint, not a release. Baseline: UEEC 2.0 in main commit 258789412afeb2255702ce182c175b5922ca6ad0. Historical formats are preserved. Proposed new wire version: 2 (separate from project generation 3.0); not approved for release.

## Fixed structures
File header 8 bytes; package header 8; package layout PL16/32/64 4/6/10; package mapping record 6; section headers SH16/32/64 6/10/18. Name lengths are 1 byte and package name indexes 2 bytes.

File sequence: file header, package headers, package layouts, package mapping records, section headers, name lengths, package name indexes, name bytes, section data. HEADER is implicit local index zero and global index zero; mapping records exclude HEADER. Stored section_count = actual count - 1 (1..64 sections).

Package header is a logical unsigned 64-bit word. Bit positions from least significant: encode 0, kernel_mode 1, user_mode 2, program 3, library 4, console 5, service 6, machine_type 7..14, machine 15..26, system_type 27..30, system 31..41, section_count 42..47, format 48..63. Serialize the word using file endianness, independently of C bitfield ABI. File endian/version byte: bit 7 endian, bits 0..6 version.

Package layout first byte: section bits 0..5, load_type bits 6..7. Second byte: reserved, zero. Remaining 2/4/8 bytes: load_address in file endian. All packages use the same SH/PL width in the initial experiment. Entry section is local; zero means absent. Nonzero must resolve to a nonempty CODE section and entry is its beginning. No entry offset field.

The two load_type bits and the eight reserved bits are reserved in Experiment 01 and must be zero. The interpretation of load_address remains open. SH16 cannot represent arbitrary 64-bit absolute addresses. A known layout alone does not guarantee absence of relocation. Target pointer width is distinct from SH/PL width.

Runtime HEADER contains actual target-width section addresses. EXIT fixture has local indexes 0 HEADER and 1 CODE; two runtime entries refer to the actual HEADER and CODE addresses. The runtime table is not an on-disk pointer array.

Record-level metadata tests were reported successful on the owner's x86-64 Ubuntu machine at c2c1141. Full-file and execution tests remain pending. Use only owner-controlled Ubuntu infrastructure.

## Runtime HEADER and loading policy (2026-12-14)

The runtime HEADER preserves the metadata and appends a table of actual absolute target addresses in local section order. There is exactly one entry per local section, including HEADER itself at index zero. Entry width follows target pointer width, not SH or PL width. Addresses are runtime values, not serialized file addresses. The file must not be modified by populating this table.

Compact files: calculate required image sizes before allocation. Monolithic placement uses one region; scattered placement uses separate regions; hybrid placement uses groups. Use anonymous memory and read/readv for payload transfer.

Granulated files: eligible page-aligned file ranges may be privately mapped directly. A contiguous eligible group may be mapped together. Independent sections may be mapped separately. HEADER needs sufficient private writable space for the address table, without overwriting metadata or payload. Distinct protection domains must not overlap a memory page. Finalize permissions separately; no writable-executable pages. File-backed mapping is not evidence of immediate physical residency.

Mixed granulation: contiguous eligible groups use private file-backed mappings; compact sections use anonymous storage and copying. Actual file offsets, lengths and target page-size constraints determine eligibility, not section size alone. This is deferred to a richer multi-section experiment. Placement and transfer mechanisms are distinct properties.

For Experiment 01 retain 144 file configurations and 432 planned execution configurations. The two-section case cannot independently demonstrate all hybrid grouping possibilities.

Open wire decisions: exact placement and padding representation in the HEADER region, name-table sentinel semantics and load_address semantics. No new fields are assigned here. The arithmetic helper computes sizes only, not a complete on-disk layout.

## Owner-approved policy clarification (2026-12-14)

section_size is the complete physical section extent in the file, including padding.
data_size is the actual data length, excluding padding. Equality is valid;
data_size greater than section_size is invalid. Section extents advance by
section_size. No additional granulation field is required.

Placement policy is independent of the file's granulation and transfer method.
The default policy is automatic; -m, -h and -s request monolithic, hybrid and
scattered placement respectively. No -a option is required. Explicit modes
must report failure rather than silently switch placement. Automatic policy
prefers monolithic, then hybrid where feasible, then scattered; invalid files
are rejected rather than retried. These are design requirements, not evidence
of an implemented or tested loader.


## Endianness clarification (2026-12-15)

The file endian bit specifies the byte order of serialized structural metadata. Package encode is independent: 0 little endian, 1 big endian, describing the package data representation. Both values are structurally valid; structural validation does not establish compatibility with the target execution environment. Packed C structures describe the format; explicit byte decoding, masks and shifts define the portable wire implementation. No new fields or changes to bit positions.

## Redesign discussion (2026-12-15)

See [design decisions](DESIGN_DECISIONS_20261215.md) for the owner discussion of common structural width, optional compact LOADINFO, name sharing and the staged roadmap. This document remains the existing wire draft until the new specification is finalized; the redesign is not implemented.
