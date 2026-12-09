# FPGA validation — 2026-12-09

Validated source: `e64588459b231c1da05ec785e052b188c91b6326`.

- [FPGA validation run 16](https://github.com/syscall64-max/UEEC/actions/runs/48237920950): 21/21 jobs successful.
- [Research CI run 64](https://github.com/syscall64-max/UEEC/actions/runs/48237920937): successful.
- [Artifact index](ARTIFACTS.json): 21 archives, GitHub-reported SHA-256 digests.

| Operation | 1 | 8 | 16 | 32 | 64 |
| --- | --- | --- | --- | --- | --- |
| AND | PASS | PASS | PASS | PASS | PASS |
| OR | PASS | PASS | PASS | PASS | PASS |
| XOR | PASS | PASS | PASS | PASS | PASS |
| NOT | PASS | PASS | PASS | PASS | PASS |

The source-defined functional vector counts per reference or decoded simulation are 4/284/308/356/452 for each binary operation and 2/284/308/356/452 for NOT. These are test executions, not necessarily distinct input vectors. This yields 5,614 vectors per simulation mode, 11,228 checks across both modes, plus 32 multi-target decoded checks (11,260 total expected from source and successful job statuses). Individual final-run logs for all 20 logic jobs have not yet been independently reconciled with these counts.

## Multi-target evidence

Job 148077518420 log directly confirms all eight combinations (LE/BE × HX8K/HX1K × original/reversed node order), each with four AND vectors. Byte identity, target and name rejection, truncated/invalid magic rejection, priority and tied-priority rejection passed. Artifact ID 16253107721.

## Interpretation

Evidence supports container storage and exact extraction of genuine iCE40 bitstreams and functional simulation of reconstructed logic. This is not physical programming, electrical or timing validation, universal FPGA support, or independently verified hardware discovery. The supplied target profile is a simulation parameter. The parser and identifier registry remain experimental.
