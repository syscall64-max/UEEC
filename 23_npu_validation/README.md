# UEEC NPU experimental validation

Research branch: `npu-stage01`. Final tested experiment commit: `b567d673cf9a103cd18646ecacee2cdae78520e9`. Date: 2026-12-11. Core format and public architecture identifiers are unchanged in this experiment.

## Scope and method

A locally compiled FP16 NVIDIA NVDLA loadable (876,880 bytes) is stored as an opaque CODE section. METADATA describes the target; RESOURCE identifies the PGM input. A native x86-64 ELF verifier checks serialized FP16 output. AArch64 Linux 4.13.3 and glibc 2.23 run inside the NVDLA virtual platform on the physical x86-64 self-hosted runner. A single simulated NVDLA device executes the trials sequentially.

Stages 04–09 recover the original loadable as a file; Stage 10B sends the mapped CODE bytes over a guest-local socket; Stage 10C replaces the pointer passed to the real Runtime::load with an address inside a UEEC mmap in the same process, via a pinned ABI interposition adapter. Stages 11–12 add name selection, architecture/target validation, and resource identity checking. The existing CLI still reads the full UEEC and uses an external PGM verified against RESOURCE. This is not device-level zero-copy, a general native UEEC loader, or independent direct execution of CPU and NPU nodes by one loader.

## Code and data

- `ueec_memory_client.c`: Stage 10B socket transport.
- `ueec_direct_adapter.c`: Stage 10C same-process load pointer.
- `ueec_select_adapter.c`: Stages 11–12 mixed-node selector.
- `../.github/workflows/npu-stage*.yml`: complete experiment orchestration, including packers and verifiers.
- `evidence/run-index.csv` and `evidence/run-index.json`: latest attempts of 22 workflow run IDs.
- `evidence/stages03b-09-extracts.json`, `evidence/stages10a-11-extracts.json`: curated outcomes from historical job logs.
- `evidence/stage07-classification.csv`: 27 trial outputs, including 9 baselines.
- `evidence/stage08-scaling.csv`: 12 measured size comparisons.
- `evidence/stage12.json`: structured final regression.
- `evidence/stage12-layouts.csv`: 48 layout records and SHA-256.
- `evidence/stage12-trials.csv`: 57 selected NPU trial records, addresses, scores, IRQ counts and CPU result.
- `evidence/stage12-rejections.csv`: 85 rejected requests with unchanged IRQ counts.
- `FAILURES.md`: failed attempts and open issues.
- `REPRODUCE.md`: environment and reproduction constraints.

These are derived evidence records, not original full logs, raw model files, or complete experiment artifacts. Source jobs are recorded in the JSON. GitHub log retention may expire; preserve full logs separately before final publication.

## Main results

| Stage | Scope | Successful inference invocations including baselines | Rejections |
|---|---|---:|---:|
| 03B | Locally compiled model, repeated digit 7 | 2 | — |
| 04 | Two single-NPU layouts | 3 | 26 |
| 05 | Four CPU+NPU layouts | 5 | 48 |
| 06 | Four three-node layouts | 10 | 40 |
| 07 | Four ten-node layouts, nine image fixtures | 27 | 40 |
| 08 | 24 layouts, 2–64 logical NPU nodes plus CPU | 26 | 240 |
| 09 | 48 layouts, all orders, SH32/SH64 | 18 | 480 + 24 SH16 packer rejections |
| 10A | ABI inventory | — | — |
| 10B | Guest-local memory transport | 4 | — |
| 10C | Same-process pointer | 4 | — |
| 11 | Eight layouts + compatible-target scenario | 19 | 5 |
| 12 | 48 layouts + compatible-target scenario | 59 | 85 + 24 SH16 packer rejections |

Rows count invocations, not independent datasets or unique test designs. Stages repeat baselines and configurations. Do not pool them as statistically independent observations. Stage 12 includes 57 direct selected inferences (48 layouts, 8 extra paired-node executions, 1 compatible-target trial), 2 file baselines, 85 actual guest rejections and 24 host packer overflow rejections. The final IRQ counter is 727, of which 703 occurred during the 57 direct selected inferences. All 85 rejected requests preserve the IRQ counter. Stage 12 runtime output hashes match the two file baselines.

Stage 08: 64 logical NPU nodes, one CPU, duplicate 56,195,028 B vs shared 947,052 B (98.3147% reduction); file storage only. All 64 nodes are checked structurally; only selected first/last nodes execute in the scaling trials. Stage 07: baseline label match 5/9; corresponding reconstructed output fidelity 18/18, not 100% classification accuracy.

## Limitations

- Experimental machine_type 5, machine 0, metadata tag 0x0500 are provisional, not ratified format assignments.
- Tests cover pinned NVDLA nv_full FP16 and selected images, not physical devices, broad accuracy, arbitrary loadables or all accelerators.
- NVDLA load accepts a pointer without a length; only trusted locally generated payloads were supplied. Structural rejection tests do not establish adversarial FlatBuffer safety.
- Mixed layouts can place CODE at unaligned offsets; observed AArch64 execution does not prove portable alignment safety. Future general loader must define alignment requirements or use an aligned buffer.
- Same-process interposition uses a specific C++ ABI and legacy loader; no device DMA sharing, concurrency, or general portable loader is claimed.
- Stage 03A upstream SDP timeout remains unresolved (see FAILURES.md).
- Third-party code and fixtures remain under their respective licenses; verify redistribution rights before publishing any binary/model archive.

## Final regression provenance

Run: https://github.com/syscall64-max/UEEC/actions/runs/48745799736 ; job 149848966220. Workflow completed successfully on 2026-12-11. Snapshot of evidence is organized after that run; the documentation commit is not a newly executed experiment.
