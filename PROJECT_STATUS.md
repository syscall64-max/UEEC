# UEEC — Project status and handoff

**Snapshot:** 2026-12-18 · `main` at `cfd4e44` · experimental stages 00–22

The current repository includes the reference format/toolchain, architecture
metadata and selective delivery, AVR/STM32 simulation experiments, a minimal
VM, benchmarks, native compilation on client/server/load paths, UEEC-to-ELF,
and experimental iCE40 bitstream integration. See [README](README.md) for the
stage map and [Paper V publication](#2026-12-07--paper-v-publication) for the
preprint and dataset. Format stability and production security are not established.

## GitHub Actions evidence at `2587894`

GitHub Actions recorded 25 successful jobs for the merge commit on `main`.
The [native workflow](https://github.com/syscall64-max/UEEC/actions/runs/48239285433)
ran 9 jobs, the [research workflow](https://github.com/syscall64-max/UEEC/actions/runs/48239285485)
ran 3, and the [extended workflow](https://github.com/syscall64-max/UEEC/actions/runs/48239285480)
ran 13. The dedicated Stage 22 FPGA evidence is tied to source commit
`e645884`, as recorded below.

## Historical CI evidence from PR #11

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
- Audit bounds, overflow, mapping permissions, relocations and untrusted input.
- Distinguish emulator results from physical hardware validation.
- Preserve historical benchmark data; no universal speed/size claim.

## Historical handoff

The October 2026 baseline notes remain in Git history and the stage evidence.
[PR #11](https://github.com/syscall64-max/UEEC/pull/11) merged on 2026-11-25.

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

## 2026-12-09 — Stage 22 FPGA integration

Stage 22 merged in `2587894`. The dedicated [FPGA workflow](https://github.com/syscall64-max/UEEC/actions/runs/48237920950)
recorded 21 successful jobs at source commit `e645884`.
Coverage included byte-identical extraction and simulation of reconstructed
AND, OR, XOR and NOT logic at 1, 8, 16, 32 and 64 bits on iCE40 HX8K-CT256.
The multi-target test covered one-bit AND for HX8K-CT256 and HX1K-TQ144,
with both container byte orders and both node orders. Physical programming,
electrical checks and timing validation remain open. See the
[validation record](22_fpga_validation/VALIDATION.md).

## 2026-12-18 — Local-only development policy

The author approved the [Local-Only Development Policy](AGENTS.md#local-only-development-policy)
at base commit `cfd4e44`. All compilation and functional testing take place
on the author's local computer. Codex may perform static source analysis
and documentation checks, provide reproducible local commands, and record
results backed by the author's evidence. Significant changes and merges
require explicit user approval.

GitHub Actions must not execute automated builds or tests under this
policy. Earlier CI entries record historical results and plans. Existing
workflow files and validation evidence are preserved. This documentation
change leaves workflow triggers and repository settings untouched. No new
build or test results are reported.
