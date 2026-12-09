# UEEC FPGA validation — Stage 22

Experimental integration of unmodified Lattice iCE40 configuration bitstreams into UEEC CODE sections. No physical FPGA is required for the functional simulation.

## Scope and evidence

See [VALIDATION.md](VALIDATION.md) and [ARTIFACTS.json](ARTIFACTS.json). The validated source commit is [e645884](https://github.com/syscall64-max/UEEC/commit/e64588459b231c1da05ec785e052b188c91b6326).

- HX8K-CT256: AND, OR, XOR, NOT at 1, 8, 16, 32, 64 bits.
- HX8K-CT256 and HX1K-TQ144: multi-node one-bit AND, both container byte orders and both node orders.
- The loader selects using a supplied target profile, not physical device discovery.
- Functional simulation uses Verilog reconstructed from extracted bitstreams with IceStorm. No physical configuration, timing validation or cycle-accurate FPGA simulation is claimed.

## Reproduce

On Ubuntu 24.04 (the CI runner):

```sh
sudo apt-get update
sudo apt-get install -y python3 yosys nextpnr-ice40 fpga-icestorm iverilog
cd 22_fpga_validation
for op in and or xor not; do
  for width in 1 8 16 32 64; do
    python3 test_widths.py "$width" "$op" || exit 1
  done
done
python3 test_multi.py
```

The exact CI workflow uses a separate one-bit AND test instead of the generalized AND1 invocation; see [workflow](../.github/workflows/fpga-validation.yml). The commands above are a convenient local reproduction path; the generalized AND1 invocation was not a separate job in the cited run.

## Source inventory

| File | Purpose |
| --- | --- |
| logic_and.v, tb.v | One-bit AND reference and exhaustive truth table |
| ueec_fpga.py | Strict single-node LE packer/extractor |
| test_decoded.py | Port mapping and redundant wire declaration normalization for symmetric AND |
| test_widths.py | HDL generation, synthesis, routing, packing, extraction, decoded simulation |
| multi_fpga.py | Experimental multi-node SH32 packer/parser, shared MD design 1, LE/BE |
| test_multi.py | Two-target selection, node order, priority, malformed input and functional checks |

## Wire profile

Existing machine_type=4 (FPGA), CODE=1, METADATA=13. Experimental machine=0 denotes iCE40 and metadata kind 0x300 denotes the ASCII target string. These identifiers are provisional, not a finalized registry. Multi-node uses shared metadata design 1 and priority kind 2. The raw FPGA payload is never byte-swapped. The parsers are narrow experimental profiles, not general UEEC parsers or a security audit.

## Limits

I/O pins are automatically assigned for simulation. Multi-bit mapping uses nextpnr routed JSON as auxiliary test evidence; UEEC alone does not currently carry the application I/O map. No physical board, configuration interface, full device coverage, or universal FPGA compatibility has been validated. Actions archives expire; the manifest records their reported digests, not permanent copies.

External tools: [Yosys](https://github.com/YosysHQ/yosys), [nextpnr](https://github.com/YosysHQ/nextpnr), [IceStorm](https://github.com/YosysHQ/icestorm), [Icarus Verilog](https://github.com/steveicarus/iverilog).
