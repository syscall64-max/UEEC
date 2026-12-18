# UEEC — Research handoff and recovery index

Snapshot: 2026-12-18. Documentation-only index for continuity across tools and accounts. Repository: [syscall64-max/UEEC](https://github.com/syscall64-max/UEEC). Author: George Modebadze. This is an index, not a replacement for the specifications, experimental archives, or evidence.

## Start here

1. Identify the requested branch and its current commit; do not infer the latest state from this dated document.
2. Read [PROJECT_STATUS.md](../PROJECT_STATUS.md) and [AGENTS.md](../AGENTS.md) on that branch.
3. Read the applicable specification and the experiment's own documentation before proposing any changes.
4. Distinguish published evidence, historical reported results, untested source, pending decisions, and future objectives.
5. Confirm stage-specific scope and acceptance criteria with the owner. Keep decisions and evidence in Git rather than relying on chat history.

## Research purpose and scope

UEEC (Unified Executable & Ecosystem Container) investigates a portable, extensible representation for executable artifacts and diverse execution environments. Research questions include structural extensibility, compatible sharing of sections, deployment-specific representations, and trade-offs among file size, loading and execution behavior. Historical prototypes and the UEEC 3.0 redesign are distinct; neither establishes a production-ready replacement for conventional executable formats.

The public research rationale and historical stages are indexed in:
- [README](../README.md)
- [Format specification (historical draft)](../FORMAT_SPECIFICATION.md)
- [Design rationale](UEEC_DESIGN.md)
- [Repository organization](REPOSITORY_ORGANIZATION.md)
- [Research catalog](../research/README.md)
- [Source inventory](../research/SOURCE_INVENTORY.md)
- [Verification matrix](TEST_MATRIX.md)

## Research generations and branch navigation

| Branch or archive | Navigation purpose |
| --- | --- |
| [main](https://github.com/syscall64-max/UEEC/tree/main) | Public reference tree and historical stage index |
| [research/ueec-3.0-exit](https://github.com/syscall64-max/UEEC/tree/research/ueec-3.0-exit) | Current redesign discussion and first experiment |
| [ueec_v2](../ueec_v2/README.md) | Organized historical research workspace |
| [Variant II](../variant-II/README.md) | Historical experimental snapshots |
| [compiler-research](https://github.com/syscall64-max/UEEC/tree/compiler-research) | Compiler research branch |
| [avr-validation](https://github.com/syscall64-max/UEEC/tree/avr-validation) | AVR research branch |
| [gpu-publication](https://github.com/syscall64-max/UEEC/tree/gpu-publication), [gpu-evidence](https://github.com/syscall64-max/UEEC/tree/gpu-evidence) | GPU research references |
| [fpga-validation](https://github.com/syscall64-max/UEEC/tree/fpga-validation), [fpga-evidence](https://github.com/syscall64-max/UEEC/tree/fpga-evidence) | FPGA research references |
| [npu-stage01](https://github.com/syscall64-max/UEEC/tree/npu-stage01) | NPU research branch |
| [vm-evidence](https://github.com/syscall64-max/UEEC/tree/vm-evidence), [vcpu-stage01](https://github.com/syscall64-max/UEEC/tree/vcpu-stage01) | VM / virtual CPU research references |
| [The-Future](https://github.com/syscall64-max/UEEC/tree/The-Future) | Future research branch |

Branch names are navigation pointers, not proof of validated results. Read branch-local status and evidence independently. Additional branches may exist.

## Publications and datasets

The authoritative index within this repository is [research/README.md](../research/README.md). DOI identifiers below are transcribed from that catalog, not independently revalidated against Zenodo in this session.

| Paper | Preprint DOI | Dataset DOI |
| --- | --- | --- |
| I | [24629751](https://doi.org/10.5281/zenodo.24629751) | [24650580](https://doi.org/10.5281/zenodo.24650580) |
| II | [24843796](https://doi.org/10.5281/zenodo.24843796) | [24872519](https://doi.org/10.5281/zenodo.24872519) |
| III | [24861360](https://doi.org/10.5281/zenodo.24861360) | [24872519](https://doi.org/10.5281/zenodo.24872519) |
| IV | [24895189](https://doi.org/10.5281/zenodo.24895189) | [24897138](https://doi.org/10.5281/zenodo.24897138) |
| V | [24939345](https://doi.org/10.5281/zenodo.24939345) | [24941808](https://doi.org/10.5281/zenodo.24941808) |

Check publication metadata, corresponding versions, scope and any subsequent records before formal citation. Do not equate a deposited preprint with peer-reviewed acceptance. Consult the accompanying original data and limitations.

## Evidence and open work

Historical research includes 12 CPU targets (native x86-64 and emulated targets), with stage-specific qualifications in the status and research documents. Emulator coverage does not imply physical hardware validation. Reported local results are not a fresh test in this session. No universal size, performance, or compatibility guarantee is established.

The UEEC 3.0 first experiment remains a specification-first redesign. The current authoritative discussion record is [DESIGN_DECISIONS_20261215.md](../UEEC_3.0/Core/Specification/DESIGN_DECISIONS_20261215.md); the workflow is [DEVELOPMENT_PROCESS.md](../UEEC_3.0/Core/Specification/DEVELOPMENT_PROCESS.md). Read these in order, including later decisions that supersede earlier proposals. The prior experimental test results do not validate the revised specification. Open semantic and acceptance questions require owner approval before implementation. Preserve rollback checkpoints.

The future research directions documented across the repository include broader heterogeneous computing experiments (CPU, MCU, GPU, NPU, FPGA, VM and other targets), toolchain development, platform compatibility and deployment studies. Detailed priorities and commitments must be agreed with the owner; they are not inferred from branch names.

## Testing and development policy

- Documentation first; owner approval of each stage's scope, specification and acceptance plan.
- No GitHub-hosted or other cloud tests. Validation only on owner-authorized Ubuntu infrastructure. Do not trigger workflows, dispatch runners, or execute tests without the applicable authorization.
- Record exact commit, execution environment, commands, observed results, limitations and skips. Never invent PASS results.
- Preserve branches, tags and historical evidence; no force pushes or destructive actions.
- No secrets or private correspondence in the public repository.
- Existing source and specifications remain unchanged by this handoff index. No builds/tests or PR/merge performed for this index.

## Account migration checklist

- Connect the destination account to the repository with appropriate access.
- Open a new UEEC project and supply this index, the active branch name, and the applicable branch-local documentation.
- Verify repository access, publications, current stage, test policy, and owner-approved decisions in the new project.
- Separately transfer any authorized research files and chat-only decisions absent from Git; do not upload private material to this public repository.
- Existing ChatGPT chats, uploaded files, memories, and account settings are not transferred by GitHub integration. Retain the original account's project until the owner confirms the migration is complete.

This index is a starting point for continuity rather than an exhaustive copy of all past discussions. Update it when the project navigation changes, without duplicating the detailed specifications or archival evidence.
