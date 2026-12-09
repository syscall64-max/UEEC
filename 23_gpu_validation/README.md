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

The ROCm release, simulator version, guest image and target must be matched and pinned. CI availability and module-load support remain unverified. No GPU execution is claimed until the actual workload succeeds.
