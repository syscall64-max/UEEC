# Research CI

The new workflow runs on push, pull request and manual dispatch. It checks published Papers II–IV archive SHA-256, nested ZIP CRC and available root SHA256SUMS manifests, and reruns Paper I E01 native structure measurements with GCC and Clang against explicit expected sizes. Archived code is not executed by the integrity job. Existing three workflows remain unchanged. This is phase one: archived Papers II–IV executable regression, full cross-toolchain provisioning, ASan/UBSan and timing reproducibility remain separate pending jobs. Do not label archive integrity as functional validation.

## Paper IV native functional reproduction

Ten parallel jobs run the published 13.10 integration snapshot's existing native Makefile targets, including baseline, ISA, multi-package, relocation, symbols, granulation, performance smoke, concurrency, security and integration. This is x86-64 regression, not the full twelve-target published matrix. Reports and logs are retained for 14 days. Paper II–III and cross-target research jobs remain pending. Results are not presumed successful before CI completes.
