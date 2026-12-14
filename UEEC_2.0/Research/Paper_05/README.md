# Paper V — UEEC to ELF conversion

Experimental snapshots for stages 13.11.1–13.11.8, including intermediate fixes.
Published by the author on 2026-12-07 (preprint, version 1.0; dataset, version v1). Publication status is author-confirmed and DOI metadata was successfully imported into ORCID; independent public download has not been verified.

- [Preprint](https://doi.org/10.5281/zenodo.24939345)
- [Dataset](https://doi.org/10.5281/zenodo.24941808)


## Reproduction and evidence

- [Dataset mirror](Dataset/): the unchanged local publication ZIP and SHA-256 manifest, imported after the author's successful integrity checks.

- `Source/UEEC_13_11_8_Final.zip`: final experimental source snapshot.
- `Results/UEEC_13_11_8_Results.zip`: functional integration and regression reports.
- `Results/UEEC_13_11_7_Results.zip`: full quantitative rerun on 2026-12-07; 324 pairs, 648 conversion records, 6,480 measured probe records. The older quantitative snapshot bundled in the final-stage archive is not a substitute for these full data.
- `SHA256SUMS`: integrity manifest for all archived snapshots.

Researcher-reported local runs on 2026-12-07: `make test-elf-final-all` (96 transfers, 192 successful executions, 96 missing-library rejections, 96 invalid-import rejections); `make test-elf-regression-all` (7 suites, 12 targets); `make test-elf-quantitative-all` (324 pairs, 648 conversions, 6,480 measured probes, 648 warmup probes). Native x86-64 and QEMU user-mode for the other eleven targets. RSS/PSS available only for native x86-64. Synthetic workloads; no general performance or production-readiness claim.

Packaging validation: all 17 input ZIP archives passed ZIP CRC checks; the full quantitative CSV files contain 648 build, 324 pair and 6,480 sample records. No functional rerun was performed by the packaging process. Earlier snapshots are retained as historical evidence, not additional successful test claims. This is an additive research import, not a change to the reference format or legacy runtime.
