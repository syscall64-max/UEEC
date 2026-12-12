# The Future — UEEC v2

This directory records future architectural proposals. UEEC v2 remains an experimental format under active development, not a finalized standard. Completed experiments remain historical evidence. No implementation changes are authorized by this record.

## 001 — 64-bit Node Header

Date: 2026-12-12
Status: Proposed; implementation deferred by the project author.

Current experimental wire header: 6 bytes. Proposed header: 8 bytes. The author's proposed C declaration is preserved verbatim:

```c
typedef struct UEEC_PACKED {
    uint64_t encode        : 1,
             kernel_mode   : 1,
             user_mode     : 1,
             program       : 1,
             library       : 1,
             console       : 1,
             service       : 1,
             machine_type  : 8,
             machine       : 12,
             system_type   : 4,
             system        : 11,
             section_count : 6,
             format        : 16;
} ueec_node_hdr, *pueec_node_hdr;
```

| Field | Previous bits | Proposed bits | Proposed logical bit positions (LSB = 0) |
|---|---:|---:|---|
| Flags (seven fields, unchanged) | 7 | 7 | 0–6 |
| machine_type | 3 | 8 | 7–14 |
| machine | 8 | 12 | 15–26 |
| system_type | 2 | 4 | 27–30 |
| system | 7 | 11 | 31–41 |
| section_count | 5 | 6 | 42–47 |
| format | 16 | 16 | 48–63 |
| Total | 48 | 64 | 0–63 |

The proposal allows 256 machine types, 4096 machine IDs per type, 16 system types, 2048 system IDs per type, and up to 64 sections if the existing count-minus-one encoding is retained. The format field remains 16 bits. There are no unallocated bits.

Before implementation: define explicit wire serialization and endian handling independently of compiler bit-field ABI; determine wire version/migration policy; audit readers, writers, loaders, generators, section limits, and research fixtures; preserve historical artifacts; and perform regression testing only on the author's self-hosted runner, never on GitHub-hosted runners. These are review considerations, not approved implementation decisions.

Scope: UEEC v2 only. UEEC v1 is excluded. No code changes or tests are requested at this time.
