# Experiment 01 — EXIT (planned)

Purpose: demonstrate 12 existing Linux CPU targets in separate single-package files. Reuse existing EXIT machine-code fixtures unchanged; document instruction bytes, assembler mnemonic and Georgian explanation only after locating the authoritative sources and checking disassembly. No new architecture expansion.

Targets from the existing Core registry: ARM32, ARM64, LoongArch64, PowerPC32, PowerPC64, RISC-V32, RISC-V64, SPARC32, SPARC64, x86, x86-64, s390x. Prior evidence is not evidence for 3.0.

Matrix: 12 targets × SH16/32/64 (matching PL) × 2 file endians × monolithic/scattered/hybrid × compact/granulated = 432 planned positive cases. 144 distinct file configurations and 432 execution configurations. Each execution case has a separate directory. Exactly one package is required; verify compatibility, do not select among packages. HEADER is local 0; CODE is local 1; entry at CODE beginning; status 0. Check exact bytes, section mapping and actual runtime addresses, permissions, malformed input and cleanup. For HEADER+CODE alone, scattered and hybrid have equivalent grouping, but remain separately recorded.

ELF comparison: same exact code bytes and behavior; minimal static ELF without CRT/libc/interpreter or optional section table; both compact and granulated where valid. Compare one-package UEEC files against individual ELF files. Multi-package comparison and selection are deferred to Experiment 02. Record padding, headers, code and total sizes. Measure full launch separately from internal loading; separate native and emulated results. PE/Mach-O size-only optional, no guest OS installation. No claimed timings.

All 432 cases are NOT RUN. Do not create CI workflows or start compilation on GitHub-hosted or Codex cloud infrastructure. Owner-controlled UEEC runner only. No arbitrary external executable fixtures.

## Loading policy checkpoint

See Core/Specification/FORMAT.md for compact, granulated and mixed transfer policy, including the appended runtime address table. Mixed granulation is deferred. Owner-local metadata tests reported 12 successful suite executions at c2c1141; full experiment remains 0/432.
