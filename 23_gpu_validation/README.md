# Stage 23 — heterogeneous CPU/GPU validation

Experimental goal: one UEEC container carries a native Linux x86-64 host program and a device-specific AMD GFX9 compute code object. The host discovers a compatible GPU through HIP, loads the selected code object, allocates device buffers, transfers input, launches the kernel, synchronizes, copies results back and checks them.

## Initial profile proposal

CPU node: machine_type=0, machine=10, system_type=2, system=2, user_mode=1, program=1. GPU node: machine_type=3, provisional machine=0 (AMD GFX9 research profile), no standalone program flag. SH32, explicit structural LE/BE. CODE carries opaque target-native payloads; initially complete host ELF and AMDGPU ELF code objects, not flattened native instruction sections. This is a bootstrap container profile, not proof of native UEEC host loading. Metadata must identify exact GPU ISA, code-object ABI, kernel symbol and host/device relationship. No new registry values are finalized. Node order must not determine host/device roles.

## Validation gates

1. Build a HIP host and separate GPU kernel code object for gfx900 using a compatible ROCm toolchain.
2. Establish a known-good unmodified workload in gem5 GFX9 simulation, without a physical GPU.
3. Package host and device payloads into the same UEEC file, validate bounds and metadata, extract exactly and compare bytes.
4. Execute the extracted CPU host, which uses HIP module loading and kernel launch to execute the extracted GPU code object in gem5. Verify actual simulator execution, not CPU arithmetic fallback.
5. Add multiple kernels, sizes, incorrect target/name and malformed file rejection, both structural byte orders and reversed node ordering.
6. Later integrate direct native UEEC host loading rather than the ELF bootstrap, subject to ABI and loader support.

## Simulator

gem5 AMD VEGA/GFX9 model: https://www.gem5.org/documentation/general_docs/gpu_models/vega

Full system model: https://www.gem5.org/documentation/general_docs/gpu_models/gpufs

The ROCm release, simulator version, guest image and target must be matched and pinned. The bootstrap workload passed in gem5; see the verified evidence below.

## Verified experimental checkpoint — 2026-12-09

[Run 18](https://github.com/syscall64-max/UEEC/actions/runs/48343609958), source commit `5b68a92df6c79f05552229294a622ee2111833fd`: compile and simulate both passed. Six uint32 operations (add, sub, mul, and, or, xor), five lengths (1, 64, 65, 257, 1024), five execution configurations (unwrapped reference and four UEEC endian/order variants). Logs contain 150 successful operation/length cases, representing 42,330 element comparisons including repeated executions. Of these, 33,864 are from extracted UEEC payloads. Byte-exact extraction and basic malformed/absent-selection checks passed. [Simulation artifact](https://github.com/syscall64-max/UEEC/actions/runs/48343609958/artifacts/16306210756).

Scope: simulated AMD gfx900 only; full host ELF and GPU HSACO are carried as opaque CODE payloads. Native UEEC host execution, additional GPU nodes, physical GPU execution and comprehensive parser security are not validated. Physical GPU tests are outside this demonstration's scope. hipMemset triggered a simulator/runtime fault in run 11; the validated workload initializes the output using host-to-device copies instead. No new GPU technology or performance superiority is claimed.

## Verified three-node checkpoint — 2026-12-09

[Run 20](https://github.com/syscall64-max/UEEC/actions/runs/48351371610), source commit `e2e599a522259958ac1b6285758601818ec24abb`: compile and simulate passed. One x86-64 host and two independently compiled AMD gfx900 HSACO modules (arithmetic: add/sub/mul; bitwise: and/or/xor) were executed in one simulated CPU process. All six node permutations in both container byte orders passed byte-exact extraction and execution. Distinct-payload priority selection in both candidate orders and equal-priority rejection passed. All 13 multi-module configurations (12 extracted plus one independent reference) passed 390 operation/length cases and 110,058 element comparisons. The two-node regression contributed 150 cases and 42,330 comparisons, yielding 540 cases and 152,388 comparisons in this run, including repeated executions. The 12 three-node containers have 334 bytes of structural overhead each. The two GPU nodes execute on the same simulated GPU, not separate physical devices. The host still uses standard HIP module loading after extraction, not native UEEC execution. Physical hardware tests are outside scope.

[Simulation artifact](https://github.com/syscall64-max/UEEC/actions/runs/48351371610/artifacts/16312140431). Artifact retention is not permanent archival.

Payload log records:

```
multi-little-012 host_multi 21792 dea24101e350453a5d9c819c2c751ab68e51035a3cd77098dd42931e7c7cbef0
multi-little-012 arithmetic.hsaco 14216 a2135b2b419f5c3e6c185953eb50556db532854494f4d2e319df9f9d1f3f2dcd
multi-little-012 bitwise.hsaco 14216 e0fb2c0e8455b308f0f42f4f8fb947a40e20d9472daae1cfa68c03360e6e1a63
```
