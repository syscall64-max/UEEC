# UEEC — Project status and handoff

**Snapshot:** 2026-11-25 · PR #11 · experimental stages 00–21

The current repository includes the reference format/toolchain, architecture
metadata and selective delivery, AVR/STM32 simulation experiments, a minimal
VM, benchmarks, native compilation on client/server/load paths and UEEC-to-ELF.
See [README](README.md) for the stage map. Format stability and production
security are not established.

## Verified CI evidence

At `c5f070bdfd33b0bdb24cddd6683db69d2ab8b714`, all three workflows completed successfully:
[native](https://github.com/syscall64-max/UEEC/actions/runs/45641085862),
[cross](https://github.com/syscall64-max/UEEC/actions/runs/45641085879),
[extended](https://github.com/syscall64-max/UEEC/actions/runs/45641085864).
The RV32 GCC/glibc source-build job passed, including ELF32 verification and configured legacy tests. All 33 jobs passed. See
[TEST_MATRIX](docs/TEST_MATRIX.md).

ARM32 stages 18–21 use QEMU 10.0.3 explicitly via --qemu-dir; the cacheflush
success check remains enabled. AVR cleanup releases the caller-owned simavr core, embedded IRQ resources,
and nine-element iomem IRQ arrays. Sanitizer checks remain enabled; the
AVR job also passed a repeat run at commit 46c0833.
Physical hardware testing is not implied by emulation.

## Consolidation of PRs 5–10

Historical validation evidence and benchmark raw samples were restored from
original Git blobs in commit `1e3e87bf2a114643ef3b142165d43c29409a5d3b`. Older TLS and native stage paths
were mapped to 10_ueec_tls_c and 18_ueec_native. Separate VM/benchmark workflow
files were superseded by the integrated workflow.

Changed TLS source fixtures and tests expand 11 to 12 targets; the clean
target differs from the older version. CPU metadata source differences
reviewed were comments only. Native compilation refactors the common runtime
and adds profiles and code output; passing tests provide regression evidence,
not a complete semantic equivalence proof. Do not close old PRs until review
and consolidation are accepted.

## Outstanding gates

- Review remaining documentation differences and native semantic edge cases.
- Keep PR #11 in draft until review; main is not changed by this handoff.
- Audit bounds, overflow, mapping permissions, relocations and untrusted input.
- Distinguish emulator results from physical hardware validation.
- Preserve historical benchmark data; no universal speed/size claim.

## Historical handoff

The October 2026 baseline notes remain in Git history and the stage evidence.

## 2026-12-06 — Research catalog and organization

Base main commit: `ef79ff61b0aed119daaf496f5deee93b66188ea4` (merge of PR #12). The historical snapshot above is retained as evidence, not a current PR status.

Papers I–IV are indexed in [research/README.md](research/README.md), with Paper IV publication and dataset released by the author. Paper V remains in preparation. This documentation-only branch does not import newer experiment sources or claim new CI results. All numbered stage paths and workflows are preserved. No code or ABI changes; runtime tests not run. Future source consolidation requires snapshot diffs, dependency review and CI.

## Variant II research snapshot — 2026-11-27

A separate [Variant II research directory](variant-II/README.md) preserves the tested snapshots for ISA dispatch, relocation, import/export and AVR metadata (stages 11–14). The researcher reported 284,112 main matrix executions and 23,676 x86-64 sanitizer executions, totaling 307,788 successful executions including repeated regression/sanitizer tests. Eleven targets used QEMU user mode; x86-64 ran natively. These are reported local research results, not new GitHub CI evidence. The legacy stage directories and reference specification remain unchanged. Standalone stage 11.1 source is unavailable in this snapshot; AVR physical execution and several experimental-format/ABI limitations remain open. Stage 15 of Variant II is not started. See the snapshot README and extracted console logs for scope and limitations.

## 2026-12-06 — Consolidation checkpoint

Backups: `backup/pre-reorganization-20261206` (02f4f8181b402a4dd821c2a7e6b23970ef352f8d) and `backup/variant-ii-pre-reorganization-20261206` (1fc2cdefaa2008db5d984c1f8e3e496b8f48e1f2). PR #13 merged at 8849f059166b9db03fece894a24be77872585fea. The existing `ueec_v2` subtree from `research/paper-01` (1b28b1dc114d04113ddebc21520b5b54f2603069) is preserved as an additive workspace, including Paper I evidence. No legacy source or workflow paths moved. The new source inventory records local archive integrity checks and remaining imports. Release notes are a proposal, not a published release. New cross-target CI remains to be checked.

## 2026-12-06 — Published dataset import

The author imported the unchanged Papers II–III and Paper IV dataset ZIPs with SHA-256 manifests in commit `086e323076e6a2645d8ee42772357e42f3b3da44`. Local ZIP checks and checksum verification passed. See [source inventory](research/SOURCE_INVENTORY.md). The archives are reproduction snapshots, not integrated source changes; nested source licensing and final Paper V validation remain open. No new experiment execution is claimed.

## Research CI phase one — 2026-12-06

Added independent research integrity and Paper I E01 native structure checks; see [scope](docs/RESEARCH_CI.md). The existing workflows are retained. New CI results must be checked on the new commit; archived executable experiments remain pending.

## 2026-12-07 — Paper V research archive

The author reported successful local final integration and regression across 12 targets (`make test-elf-final-all`, `make test-elf-regression-all`), plus a full quantitative rerun (`make test-elf-quantitative-all`). Final integration: 96 transfers, 192 positive executions, 96 missing-library and 96 invalid-import rejections. Regression: seven suites. Quantitative rerun: 324 pairs, 648 conversions, 6,480 measured probes and 648 warmup probes. Native x86-64; other eleven targets use QEMU user mode. The author verified all entries of the SHA-256 manifest before uploading 15 source ZIPs and two results ZIPs at `3cb1b6f998283a422374170f0f5a7fabc78a650e`. See [Paper V archive](ueec_v2/Research/Paper_05/README.md). These are reported local experiments, not GitHub CI execution. No legacy source, ABI or wire-format changes. Manuscript and dataset publication pending; archived source licensing review remains open.

## 2026-12-07 — Paper V publication

The author confirmed publication of the [preprint](https://doi.org/10.5281/zenodo.24939345) and [dataset](https://doi.org/10.5281/zenodo.24941808) and added both to ORCID with public visibility. The local dataset package has SHA-256 `4865d4b72072c1c4981cb8574d927ba42bdbeb3647360e3560e1e712b5340e93`; ZIP CRC passed and its MD5 matches the author's Zenodo screenshot. Independent public download not verified. The author uploaded the unchanged local publication package (4,864,943 bytes) and SHA-256 manifest in commit `0926149d9c99108a51d6c9a7e3fde6473962c2e8`; local ZIP CRC and checksum verification passed. The package is preserved in [Dataset](ueec_v2/Research/Paper_05/Dataset/). No runtime, format or ABI changes; no new functional tests run.

## 2026-12-14 — UEEC 3.0 design bootstrap

Separate development branch only. Versioned directories added with historical tree references; original paths retained for compatibility pending migration review. No active .github workflows on this branch; do not open a PR or merge while legacy hosted CI policy remains unresolved. UEEC 3.0 header and draft EXIT experiment design added. No build, tests, runner dispatch or benchmark. Load address semantics and wire version are open design gates.

## 2026-12-14 — Single-package scope and metadata primitives

Experiment 01 now requires exactly one package per file. 144 planned file configurations; 432 execution configurations. Experiment 02 (selection and multi-package) deferred. Added explicit endian integer read/write helpers, control-byte encoding, metadata unit test source, and a case-directory inventory generator. No compilation or tests executed. No CI enabled. Address and granulation semantics remain open.

## 2026-12-14 — Metadata record writer

Added bounded explicit serializers for file/package/layout/mapping/section headers and byte-level metadata test source. No complete file generator yet; load mode and granulation remain unresolved. No compilation or tests run.

## 2026-12-14 — Metadata readers and checked size arithmetic

Added bounded record readers for file, package, layout and section metadata, plus checked addition, multiplication and rounding primitives. Added round-trip and rejection test source. These are structural primitives, not a full file parser or granulation policy. No compilation or execution performed. No CI changes.

## 2026-12-14 — Record-level EXIT validation

Added mapping decoder and single-package metadata relationship checks with rejection test source. Scope is record-level only; full file layout, name tables, granulation and load semantics remain open. Not compiled or tested. No CI or runner dispatch.

## 2026-12-14 — Owner-local validation and HEADER sizing

Owner reported 4/4 strict GCC metadata suites twice and 4/4 ASan/UBSan suites with leak detection enabled at c2c1141, x86-64 Ubuntu GCC 15.2.0. Added evidence summary, agreed compact/granulated/mixed loading design, and checked logical runtime HEADER size helper with test source. New source NOT RUN; full generator and validator remain pending. No active CI added.

## 2026-12-14 — Runtime HEADER arithmetic plan

Owner reported PASS for test_header_size at 94ae85e. Added pure checked arithmetic for runtime metadata/table offsets and region rounding, with 384 loop cases and boundary assertions. Caller-provided alignment and granule are experimental parameters, not a ratified wire policy. New suite NOT RUN. No compilation or execution performed by assistant.

## 2026-12-14 — Section extent invariants

Owner reported PASS for test_header_plan at cfc0545 (14 suite executions total, six distinct suites). Documented approved reserved bits, section/data size semantics and default/explicit placement policy. Added non-executing checked file extent validator and boundary test source. New suite NOT RUN. Complete file parser, generator and loader remain pending. No CI changes.

## 2026-12-14 — Structural integration

Owner reported PASS for test_file_spans at d8f21c3 (15 suite executions, seven distinct suites). Added bounded non-executing integration of metadata readers, record validation and extent validation for one named package and two sections. Fixture assumptions: one nonempty name at index zero; HEADER starts at file offset zero, data_size equals metadata length; exact file extent, no trailing bytes; encode zero as in prior record validator. These are narrow test-profile assumptions, not newly ratified general wire rules. Test source covers 144 inert configurations, all truncations, trailing bytes, reserved bits and name errors, and compiles packed structure assertions. NOT RUN. No CI changes.

## 2026-12-14 — Local Makefile interface

Owner reported PASS for test_structure at c469a5e (16 suite executions, eight distinct suites). Added local make all, test, sanitize, x86-64, clean and help targets. Unique temporary build directories cleaned on exit; other architecture targets fail explicitly pending implementation. No new tests run; Makefile awaits owner validation. No hosted CI.

## 2026-12-14 — Synthetic file I/O integration

Owner reported make all: eight strict and eight ASan/UBSan suites PASS at 4ba8963; make clean completed. Cumulative 32 suite executions. Added fixed inert metadata fixture file round-trip test: 144 profiles, exact byte comparison, padding checks, structural validation and automatic temporary file cleanup. This is not a general executable generator or loader. New test NOT RUN; existing Makefile discovers it automatically. No hosted CI.

## 2026-12-14 — Abstract strategy policy

Owner reported make all PASS (nine strict and nine sanitizer suites) at f168299; make clean completed. Cumulative 50 suite executions. Added pure policy decision model and 75 assertions across simulated availability, explicit/automatic choices and invalid inputs. No actual resource allocation or loader implementation. New test NOT RUN; Makefile discovers it automatically. No hosted CI.

## 2026-12-14 — Aggregate size accounting

Owner reported make all PASS (ten strict and ten sanitizer suites) at cd8d35c; make clean completed. Cumulative 70 suite executions. Added inert-record aggregate size accounting with six granules, 1..64 record counts and overflow/rejection assertions. This is a size statistics model only, not an actual image placement or loader. New suite NOT RUN. Existing Makefile discovers it automatically. No hosted CI.

## 2026-12-14 — Cross-component regression

Owner reported make all PASS (eleven strict and eleven sanitizer suites) at b5a08d1; make clean completed. Cumulative 92 suite executions. Added one integrated regression suite covering 144 fixed inert metadata profiles, decoded size accounting, independent HEADER arithmetic for 4/8-byte widths, and simulated strategy selection including rejection of truncated input. No actual memory placement or execution. New suite NOT RUN. Existing Makefile discovers it automatically. No hosted CI.

## 2026-12-15 — Static audit corrections

Owner reported 12 strict and 12 sanitizer suites PASS at 4fb76ea; cumulative 116 executions. Clarified independent file/package endian semantics, corrected record-level reserved load_type validation, added four endian combinations and reserved-value tests. New matrix inventories use x86-64; existing case records are retained and their status reused. Existing x86_64 inventories are not migrated automatically. Tests NOT RUN; owner-local testing only. No wire layout changes.

## 2026-12-15 — Redesign discussion documented

See [UEEC 3.0 design decisions](UEEC_3.0/Core/Specification/DESIGN_DECISIONS_20261215.md). Documents common structural width, independent endianness, optional final always-compact LOADINFO, relocation/import metadata roles, separate EXPORT/RESOURCE, shared names and deferred multi-package ISA/distribution work. Open wire decisions explicitly recorded. Docs only; no tests run. Backup preserved at 4fb76ea. Static audit changes at 81c2ca6 await local tests.

## 2026-12-15 — Specification-first research process

Owner requires discussion and approved stage-specific documentation before implementation, specification-derived tests, synchronized revisions of documentation/source/tests, owner-local validation, and closure before advancing. See [development process](UEEC_3.0/Core/Specification/DEVELOPMENT_PROCESS.md). Added corresponding AGENTS.md instruction. Documentation only; no implementation changes or tests run. First-stage wire specification still requires final decisions and owner approval.

## 2026-12-15 — Further design decisions

Updated [design decisions](UEEC_3.0/Core/Specification/DESIGN_DECISIONS_20261215.md): retain Package Header format and unchanged File Header in Experiment 01; exactly one CODE section per package; eliminate the separate Package Layout table; mandatory package names with shared name indices (superseding optional-name proposal). LOADINFO runtime-table handling remains undecided. Documentation only; no implementation or test changes; no tests run.

## 2026-12-15 — Runtime design and incremental development decisions

Updated design discussion and development process: separate runtime section count/address width; LOADINFO excluded from runtime table; optional name-storage reuse with full preservation mode; environment-derived granulation without new wire fields; section-type final permissions; incremental shared headers and identifiers. Exact runtime layout, name-policy default/interface, current type IDs and revised wire acceptance plan remain open. Documentation only; no source changes, compilation or tests. Design discussion continues pending owner approval.
