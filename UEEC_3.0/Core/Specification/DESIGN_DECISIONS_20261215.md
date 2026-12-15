# UEEC 3.0 — Design decisions, 2026-12-15

Status: owner discussion record and redesign proposal, not a ratified wire specification or implemented feature set. Baseline implementation: 81c2ca6211d2af76bd1c08669a653ff52eb11e5c. Tested rollback checkpoint: 4fb76ea7ad8da2f8c230329b61e9f162e9310bf5, branch backup/ueec-3.0-before-audit-20261215. The existing FORMAT.md describes the previous wire draft; this document records the intended evolution. Historical UEEC 1.0 and 2.0 remain unchanged.

## 1. Principles

- Universal representation across little- and big-endian systems, including bi-endian architectures.
- File structural width is independent of target address width.
- Homogeneous arrays of fixed-size records within each table.
- Avoid mandatory information that is only needed by particular targets.
- Separate file structure, load-time information and persistent runtime information.
- Prefer compact representation and extensibility without unnecessary fields.
- C packed declarations are descriptive. Portable wire readers/writers use explicitly defined byte order, masks and shifts, not direct casts to C bitfields.

## 2. Two independent endian properties

File header ueec_hdr.endian describes how structural metadata is encoded. The magic is read first; the immediately following byte contains an endian flag and version. A single byte is readable regardless of host endian. In the existing draft bit 7 is endian, bits 0..6 version. No change of these bit positions was agreed.

Package header ueec_package_hdr.encode describes package information byte order, independently of the file metadata byte order. Both 0 (little) and 1 (big) are structurally valid. Target compatibility is a separate question. Do not classify encode as reserved or equate it with file endian.

Different packages can share data sections when the actual representations are compatible. For identical multi-byte data differing only by endian, two representations suffice; byte-oriented data may be shared across endian groups. ABI, alignment and data-width differences may require further representations. A processor family alone does not determine the active endian mode.

## 3. Common structural width

The owner wants one common format selector governing section size/offset representation, with 16-, 32- and 64-bit variants. The selector controls record widths, not processor bitness or number of sections. Tables should not mix record sizes. No separate LOADINFO format selector is desired.

Existing code has a 16-bit format field in each package header; moving the selector to the file header was proposed, but exact placement, bit allocation and preservation of the existing 8-byte file header remain open. The existing draft values 0/1/2 correspond to 16/32/64 bits. Whether these values are retained in the redesign is to be confirmed. Do not silently change the wire version.

## 4. Section roles

| Section | Role | Lifetime |
|---|---|---|
| HEADER | Structural metadata | Runtime as required by existing model |
| CODE | Program code | Runtime |
| DATA | Program data | Runtime, later experiment |
| RODATA | Read-only data | Runtime, later experiment |
| RESOURCE | Program resources such as images and bitmaps | Runtime as needed, separate from LOADINFO |
| EXPORT | Exported function and variable descriptions | Available for runtime lookup |
| LOADINFO | Optional load-time auxiliary information | Not part of persistent runtime image |

LOADINFO is the agreed working name, not a general-purpose resource container. Relocation and import descriptions belong to LOADINFO rather than mandatory separate sections. EXPORT remains separate because runtime library/symbol lookup can require it later. Deferred binding, if supported later, needs separate lifetime rules; not part of the first experiment.

The intended redesign removes the mandatory load_address field from the basic Package Layout and places optional address-related descriptions in LOADINFO. Exact revised Package Layout, address interpretation, relocation and import encodings are not specified here. The prior two load_type bits were reserved in Experiment 01; their future disposition is open.

## 5. LOADINFO directory

Agreed logical layout: header, homogeneous directory array, information blocks. The header contains a 16-bit count of directory entries, not the number of individual relocation/import/etc. records. Maximum representable count is 65535. Type is 16 bits. Offset and size inherit the common structural format. Offsets are section-relative byte positions, not target virtual addresses; size is a byte length.

| Width | Header bytes | Directory entry fields | Serialized entry bytes |
|---|---:|---|---:|
| 16 | 2 | type:u16, offset:u16, size:u16 | 6 |
| 32 | 2 | type:u16, offset:u32, size:u32 | 10 |
| 64 | 2 | type:u16, offset:u64, size:u64 | 18 |

The field layout is conceptual, not permission to reinterpret native C memory as wire data. File metadata endian is the proposed encoding for the directory; exact payload encodings need individual specifications.

Information types discussed:
- LOAD_ADDRESS: optional section placement requirements; first intended type.
- ISA_REQUIREMENTS: processor features/instruction-set requirements; deferred to multi-package work.
- RELOCATION, IMPORT, dependency information: future load-time descriptions.

Provisional numeric IDs discussed: 0 reserved, 1 LOAD_ADDRESS, 2 ISA_REQUIREMENTS. Not assigned in code or ratified. Unknown mandatory/optional type handling, duplicate type policy, empty directory policy, payload encodings and exact validation rules remain open. Structural validation must check counts, arithmetic, ranges, and incompatible overlaps before consuming data.

## 6. LOADINFO is always compact

Owner-approved rule: if present, LOADINFO is the final physical section of the file. Granulation never applies to it. Its section_size equals data_size; no granulation padding. Its presence must not prevent monolithic placement of eligible runtime sections. It is excluded from persistent runtime image and from runtime granulation/placement decisions. Temporary access to its information is distinct from persistent mapping.

Other sections retain section_size as full physical extent, data_size as actual bytes excluding padding. No new granulation flag is required by this decision. Exact multi-package treatment of shared or multiple load-information blocks is deferred.

## 7. Names and package identity

Preserve existing name sharing: file header names is the number of stored names; name_lengths array (u8), package_name_index array (u16), and concatenated name data. Several packages may reference the same stored name (e.g. architecture-specific variants of one program). A package may have no name. A proposed sentinel is 0xFFFF, outside valid indices if names is a u16 count; its final meaning and whether an index array exists when names=0 remain open. Encoding and duplicate-name policy require confirmation.

Future package selection by explicit index or name; a name may correspond to several packages, so compatibility and ambiguity policy must be specified. One-package experiment requires no selection algorithm. Earlier discussion of automatic selection when no identifier is supplied is a future proposal, not implemented behavior.

## 8. Experiment roadmap

Experiment 01: exactly one package, HEADER and CODE, optional final compact LOADINFO. Revisit basic structural specification first; verify non-executing metadata fixtures and the agreed section-size invariants. No ISA variant selection or multi-package distribution work in this phase. Existing 144 planned file profiles and 432 planned execution profiles belong to the previous two-section design and must be reviewed before adopting a revised matrix. Existing local test results do not validate the new draft.

Experiment 02 and later: multiple packages, shared names and compatible physical sections, architecture/OS/ABI/endian and ISA requirements, alternative code representations. Selection must distinguish compatibility from performance preference; more ISA features do not guarantee better performance.

Future ecosystem concept: a server stores the universal artifact and distributes a compatible, structurally complete subset for a declared client execution environment. This can reduce network transfer and client storage while increasing server artifact size. Integrity/authenticity, environment compatibility, selection policy and protocol design remain separate future work; no protocol or implementation specified.

## 9. Decisions still needed

1. File header common format selector placement and bit allocation; wire version/migration.
2. Revised Package Header and Package Layout after removal of mandatory address.
3. LOADINFO section type number and final information type registry.
4. LOAD_ADDRESS semantics, including optional presence and target-specific address model.
5. Directory endian/payload rules, unknown types, bounds/overlap and duplicate rules.
6. Name sentinel, names=0 layout, name encoding and later selection ambiguity.
7. Runtime HEADER address-table treatment for non-runtime sections and alignment.
8. Revised structural fixtures and matrix, including absent/present LOADINFO.

## 10. Evidence and work policy

The owner reported 116 successful suite executions cumulatively at the earlier tested checkpoint, including 12 strict and 12 sanitizer suites at 4fb76ea. This is historical local structural-test evidence, not evidence of the redesign or actual execution across 12 architectures. Static audit fixes at 81c2ca6211d2af76bd1c08669a653ff52eb11e5c still await owner-local testing. No hosted GitHub tests, no cloud compilation, no runner dispatch. Preserve the backup until the owner confirms successful local testing and explicitly approves deletion. Documentation-only change: no C, Python, Makefile, wire or runtime implementation changes in this commit.
