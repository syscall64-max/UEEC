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

Owner decision in the subsequent discussion: retain the existing 16-bit format field in Package Header for Experiment 01. File Header remains 8 bytes with its existing fields and seven version bits; no additional format field is added there. LOADINFO directory widths follow the Package Header format. Existing draft values 0/1/2 correspond to 16/32/64 bits. Multi-package common-table width consistency must be resolved before Experiment 02. Do not silently change the wire version.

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

Owner decision in the subsequent discussion: each package has exactly one CODE section. Different packages in the same file may reference different CODE sections. The separate Package Layout table is eliminated in the redesign, including PL16/PL32/PL64, its entry-section selector, load_type, reserved fields and mandatory load_address. Optional address-related descriptions belong to LOADINFO. No replacement entry-section selector is required under the one-CODE-per-package rule. The existing section_count field is retained; its established count-minus-one encoding includes HEADER. Address interpretation, relocation and import encodings remain unspecified.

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

Earlier provisional numeric IDs are not a ratified registry. Owner decision: introduce only identifiers needed by the current experiment, starting with LOAD_ADDRESS; do not preassign future ISA, relocation, import or other types. Add each when its own stage is specified. Unknown mandatory/optional type handling, duplicate type policy, empty directory policy, payload encodings and exact validation rules remain open. Structural validation must check counts, arithmetic, ranges, and incompatible overlaps before consuming data.

## 6. LOADINFO is always compact

Owner-approved rule: if present, LOADINFO is the final physical section of the file. Granulation never applies to it. Its section_size equals data_size; no granulation padding. Its presence must not prevent monolithic placement of eligible runtime sections. It is excluded from persistent runtime image and from runtime granulation/placement decisions. Temporary access to its information is distinct from persistent mapping.

Other sections retain section_size as full physical extent, data_size as actual bytes excluding padding. No granulation flag or granule-size field is permitted in the redesign. Granulation constraints are obtained from the current execution environment; the file supplies section locations and extents, data sizes and endian information. The actual file layout must be assessed against the environment, not assumed compatible merely because the source system used granulation. Windows page size and allocation granularity are distinct. Exact multi-package treatment of shared or multiple load-information blocks is deferred.

## 7. Names and package identity

Preserve existing name sharing: file header names is the number of stored names; name_lengths array (u8), package_name_index array (u16), and concatenated name data. Several packages may reference the same stored name (e.g. architecture-specific variants of one program). Final owner decision in the subsequent discussion supersedes the earlier optional-name and sentinel proposal: every package must have a name. Each package references exactly one stored name through its u16 index. A stored name may belong to one or several packages. For a nonempty package table, names must be nonzero, and each package name index must be strictly less than names. No unnamed-package sentinel is defined; 0xFFFF is not a valid name index. For Experiment 01, exactly one package and its one stored name are required. Name encoding, empty-string policy and whether unreferenced or duplicate stored names are allowed in later multi-package files remain to be finalized.

Future package selection by explicit index or name; a name may correspond to several packages, so compatibility and ambiguity policy must be specified. One-package experiment requires no selection algorithm. Earlier discussion of automatic selection when no identifier is supplied is a future proposal, not implemented behavior.

## 8. Experiment roadmap

Experiment 01: exactly one package, HEADER and CODE, optional final compact LOADINFO. Revisit basic structural specification first; verify non-executing metadata fixtures and the agreed section-size invariants. No ISA variant selection or multi-package distribution work in this phase. Existing 144 planned file profiles and 432 planned execution profiles belong to the previous two-section design and must be reviewed before adopting a revised matrix. Existing local test results do not validate the new draft.

Experiment 02 and later: multiple packages, shared names and compatible physical sections, architecture/OS/ABI/endian and ISA requirements, alternative code representations. Selection must distinguish compatibility from performance preference; more ISA features do not guarantee better performance.

Future ecosystem concept: a server stores the universal artifact and distributes a compatible, structurally complete subset for a declared client execution environment. This can reduce network transfer and client storage while increasing server artifact size. Integrity/authenticity, environment compatibility, selection policy and protocol design remain separate future work; no protocol or implementation specified.

## 9. Decisions still needed

1. Wire version/migration; File Header stays unchanged and Package Header retains format in Experiment 01. Multi-package width consistency is deferred.
2. Final revised file-table ordering and compatibility rules after elimination of the Package Layout table.
3. Current-stage LOADINFO section and LOAD_ADDRESS numeric identifiers only; defer future registry entries until their own stages.
4. LOAD_ADDRESS semantics, including optional presence and target-specific address model.
5. Directory endian/payload rules, unknown types, bounds/overlap and duplicate rules.
6. Name encoding, empty-string policy, later duplicate/unreferenced-name policy and selection ambiguity. Mandatory package names are decided; no unnamed sentinel.
7. Exact Runtime HEADER serialization, alignment and name-retention policy interface; see section 12. LOADINFO is excluded from the runtime count and address array but included in the file section count.
8. Revised structural fixtures and matrix, including absent/present LOADINFO.

## 10. Evidence and work policy

The owner reported 116 successful suite executions cumulatively at the earlier tested checkpoint, including 12 strict and 12 sanitizer suites at 4fb76ea. This is historical local structural-test evidence, not evidence of the redesign or actual execution across 12 architectures. Static audit fixes at 81c2ca6211d2af76bd1c08669a653ff52eb11e5c still await owner-local testing. No hosted GitHub tests, no cloud compilation, no runner dispatch. Preserve the backup until the owner confirms successful local testing and explicitly approves deletion. Documentation-only change: no C, Python, Makefile, wire or runtime implementation changes in this commit.

## 11. Subsequent owner decisions — 2026-12-15

The latest decisions supersede conflicting earlier proposals in this discussion record:

- Retain format in Package Header for the single-package experiment; unchanged 8-byte File Header.
- Exactly one CODE section per package; preserve section_count. Remove the whole Package Layout table, not merely its address field. LOADINFO remains optional and always compact, at the end of the file.
- Mandatory package names with shared name indices; no unnamed sentinel or nameless package profile. The earlier tentative approval of optional names was superseded by this decision.
- Superseded by the later runtime HEADER decisions in section 12.

These are design decisions, not changes to the existing wire implementation. The first-stage full specification and acceptance plan still require completion and owner approval under DEVELOPMENT_PROCESS.md.

## 12. Runtime HEADER, granulation and protection — further owner decisions, 2026-12-15

File section_count describes all sections, including LOADINFO when present. Runtime HEADER has a separate 16-bit count of loaded sections, followed by an address array whose element width is the target address width (16/32/64 bits), not the package format selector. In Experiment 01, HEADER and CODE are the two runtime sections; LOADINFO is not represented in the runtime address array. The serialized file remains unchanged. Exact runtime representation and ABI alignment must be specified separately.

Owner proposed reusing the name-table space after selection to reduce HEADER expansion. The complete original name representation must also be preservable through a loader policy setting. The two modes are preservation and optional reuse of name-table storage; default preservation was proposed by the assistant, not explicitly approved. Reuse is allowed only after the information is no longer needed or is retained elsewhere. Check whether existing space, including available padding, suffices; otherwise expansion is required. Exact mode marker, layout boundaries and alignment remain to be finalized. Owner proposed zero padding to an even byte boundary for the name block; two-byte alignment alone does not guarantee natural alignment of wider entries. The accounting model must distinguish padding from meaningful data. No claim of measured memory savings.

Granulation is an environment property, not a wire field. Obtain relevant system constraints rather than recording a granule size or granulation flag. LOADINFO remains always compact and last, and excluded from persistent runtime image and runtime placement policy. A target without virtual-memory paging needs its own environment-specific policy; do not assume all systems provide paging.

Final section access rights derive from section type, not new per-section permission flags. For Experiment 01 HEADER is read-only and non-executable; CODE is readable and executable, not writable; LOADINFO is not part of the persistent execution image. These are final-state requirements, not implementation instructions or evidence of implementation.

## 13. Incremental definitions and headers

Maintain one shared Core/Headers directory. Extend existing headers as research stages progress; do not duplicate per-stage copies of shared definitions. Include only structures, constants and identifiers needed by current or completed experiments. Add new architecture identifiers, section types and information types when the corresponding stage requires them, with specification, source and tests updated together. Preserve prior states through Git history and regression evidence. Do not silently reassign established identifiers. LOAD_ADDRESS is the sole intended LOADINFO information type for the current stage; future features remain conceptual.

The current stage remains in design discussion. No implementation or test execution authorized by this document update.
