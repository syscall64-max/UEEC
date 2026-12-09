# UEEC: Experimental Demonstration of Heterogeneous CPU–GPU Program Integration

George Modebadze

Research preprint — 9 December 2026

## Abstract

The Unified Executable & Ecosystem Container (UEEC) is an experimental executable-container architecture supporting multiple program nodes and shared sections. This study demonstrates a restricted heterogeneous packaging profile containing an x86-64 host executable and independently compiled AMD gfx900 GPU code objects. The experiment uses gem5 simulation with the HIP runtime, extracting complete ELF and HSACO payloads from UEEC containers before execution. Two-node and three-node configurations were evaluated with both container byte orders. All six permutations of the three-node configuration were tested. Six unsigned 32-bit arithmetic and bitwise operations were evaluated at five input lengths. The final continuous-integration run recorded 540 successful operation/length cases and 152,388 element-wise comparisons, including repeated executions and independent reference runs. The three-node container added 334 bytes to 50,224 bytes of payload. The results establish feasibility within the tested simulation profile, rather than native UEEC execution, hardware validation, performance superiority, or general GPU compatibility.

## 1. Introduction

Heterogeneous applications may require host processor code and independently compiled accelerator code. UEEC provides a node-oriented container architecture in which multiple program components can be represented within one file. This study examines whether the architecture can package and recover independently compiled CPU and GPU objects and preserve their functional interaction. It does not propose a new GPU instruction set, GPU compiler, or GPU execution technology.

## 2. Experimental architecture

The restricted profile uses a UEEC header, node records, node-to-section mappings, section descriptors, names, CODE payloads and a shared METADATA section using design 1. The experimental metadata identifies CPU and GPU targets and selection priorities. The GPU target metadata identifier 0x400 is provisional. The parser accepts a bounded profile of 2–64 nodes with exactly one CPU node and at least one GPU node; the functional experiments cover two and three nodes only. The target string's ABI label is not independently validated by the parser. Complete existing ELF and HSACO objects are embedded as opaque CODE payloads; their internal layouts are not converted into native UEEC sections.

The CPU program and device programs are independently compiled. In the three-node case, one GPU module provides addition, subtraction and multiplication; another provides bitwise AND, OR and XOR. Both modules are loaded into one simulated GPU environment by one host process using standard HIP module APIs. Selection by target and name, priority selection between distinct payloads, and rejection of tied priorities are tested separately from execution.

## 3. Environment and method

The validated source is commit e2e599a522259958ac1b6285758601818ec24abb. The workflow uses gem5 v24.0.0.1, the VEGA_X86 model, gfx900 and a pinned ROCm container (digest sha256:9c1c322bf4571a9f9d0b3f20c742ebf4b1e16e6193d7d5224ed97579923c2daf). The device objects are built using hipcc --genco and extracted from the compiler bundle. Inputs use unsigned 32-bit arithmetic and are deterministically generated; lengths are 1, 64, 65, 257 and 1024, with a workgroup size of 64. Output buffers are initialized using host-to-device copies. Each returned element is compared with a CPU-computed reference. The use of copies avoids a hipMemset failure observed in an earlier simulator/runtime experiment; it is not a demonstrated fix to that failure.

The two-node test covers four UEEC variants (two byte orders and two node orders) plus an independent reference. The three-node test covers twelve UEEC variants (two byte orders and all six node permutations) plus an independent reference. Payload extraction is checked by byte equality. Container structural byte order is varied without changing the embedded ELF/HSACO byte order. Negative checks include malformed containers and missing selections, with additional duplicate-CPU and ambiguous-priority checks in the three-node experiment.

## 4. Results

GitHub Actions run 48351371610 completed both compile and simulation jobs successfully.

| Configuration | Execution configurations | Operation/length cases | Element comparisons |
|---|---:|---:|---:|
| Two-node UEEC | 4 | 120 | 33,864 |
| Independent two-node reference | 1 | 30 | 8,466 |
| Three-node UEEC | 12 | 360 | 101,592 |
| Independent three-node reference | 1 | 30 | 8,466 |
| Total | 18 | 540 | 152,388 |

All listed cases passed. Counts include repetitions of identical input lengths and workloads and must not be interpreted as independent unique test inputs. The 18 configurations each cover six operations and five lengths, or 8,466 element comparisons.

| Three-node component | Bytes |
|---|---:|
| CPU host | 21,792 |
| Arithmetic HSACO | 14,216 |
| Bitwise HSACO | 14,216 |
| UEEC structural overhead | 334 |
| Total | 50,558 |

The overhead is approximately 0.665% relative to the combined original payloads. Both GPU objects have the same length but different SHA-256 digests. This size measurement characterizes the tested container only; it is not a compression or comparative performance result.

## 5. Limitations

The experiment is restricted to one simulated AMD gfx900 GPU. Physical GPU testing is outside scope. Multiple GPU program nodes do not imply multiple GPU devices. Execution uses standard HIP after extraction, rather than a native UEEC loader. Other vendors, GPU generations, code object ABIs, concurrent execution, performance benchmarking, comprehensive parser security and general multi-node limits remain unvalidated. No claim of superiority over ELF, PE/COFF or other containers is made.

## 6. Conclusion

The results demonstrate that the tested UEEC profile preserves independently compiled heterogeneous program components through packaging, target/name selection and byte-exact recovery. The recovered host and two GPU modules successfully cooperate within the simulated environment across all twelve three-node structural variants. This provides a reproducible experimental basis for further investigation of native heterogeneous loading and broader device support.

## 7. Reproducibility and evidence

Source: https://github.com/syscall64-max/UEEC/tree/e2e599a522259958ac1b6285758601818ec24abb/23_gpu_validation

Workflow: https://github.com/syscall64-max/UEEC/actions/runs/48351371610

Simulation artifact: 16312140431; SHA-256 a46e0bda3c8776f11686dde19e3354f1b6ebd6e24bae707307ae36a0cdbc4bf6.

Compiled binary artifact: 16305524829; SHA-256 0ec3dd0eebc1763481e6248aed8d59c2c90342c62d7dbbdb2c598c8c8eae8891.

The original archives were preserved in the dedicated gpu-evidence branch. GitHub archival run 48373592231 verified both original artifact digests, ZIP integrity, and byte-exact reconstruction of the split simulation archive. The permanent evidence manifest is available at https://github.com/syscall64-max/UEEC/tree/gpu-evidence/evidence/gpu/run-48351371610. A dataset DOI has not yet been assigned.

## References

- UEEC source and experimental workflow, validated commit and run listed above.
- gem5 v24.0.0.1 source: https://github.com/gem5/gem5/tree/v24.0.0.1
- gem5 GPU model documentation: https://www.gem5.org/documentation/general_docs/gpu_models/
- HIP documentation: https://rocm.docs.amd.com/projects/HIP/


