# UEEC FPGA research package

Date: 2026-12-09. Author: George Modebadze.

## Provenance

- Validated implementation: e64588459b231c1da05ec785e052b188c91b6326
- Main integration: 258789412afeb2255702ce182c175b5922ca6ad0
- FPGA CI: https://github.com/syscall64-max/UEEC/actions/runs/48237920950
- Archival CI: https://github.com/syscall64-max/UEEC/actions/runs/48239465553
- Archived evidence commit: 5f4ef6f
- [Methods and reproduction](../../22_fpga_validation/README.md)
- [Validation report](../../22_fpga_validation/VALIDATION.md)
- [Original artifact metadata](../../22_fpga_validation/ARTIFACTS.json)

## Verify

From the package root:

```sh
cd evidence/fpga/run-48237920950
sha256sum -c SHA256SUMS
for f in *.zip; do unzip -t "$f" || exit 1; done
```

The 21 original artifact ZIPs were downloaded and matched against the GitHub-reported SHA-256 and byte counts. The full workflow log ZIP was downloaded and tested for integrity; its digest was computed at archival time. All 22 ZIPs are recorded in SHA256SUMS.

## Results

21 successful CI jobs, 11,260 functional checks (5,614 reference and 5,646 reconstructed logic). Twenty single-node HX8K configurations and eight multi-target scenarios, each with four input vectors. The single-node overhead is 110 bytes per 135,100-byte bitstream (0.0814% relative to payload).

## Limitations

No physical FPGA configuration, electrical or timing validation, universal FPGA support, or hardware discovery. Priority test used identical payloads for the competing same-target nodes, so it does not independently discriminate which payload won. The research profile identifiers are provisional. The dataset is a Git repository snapshot; Zenodo publication has not yet occurred.
