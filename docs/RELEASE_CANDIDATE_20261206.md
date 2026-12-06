# Proposed experimental release — v0.1.0-alpha.2

**Draft release notes only; not a published GitHub release.** Proposed tag requires review and must not change the on-disk version.

- Research catalog and citation information for Papers I–IV.
- Historical Variant II source/evidence archive, separate from legacy stages.
- Existing platform-oriented `ueec_v2` workspace and Paper I experiment evidence.
- Published Papers II–IV dataset ZIPs preserved with SHA-256 manifests.
- No changes to legacy source paths, existing CI definitions or reference wire-format semantics.

Release gates: published dataset ZIP import and local integrity checks completed; review nested source licensing/provenance before extraction or integration; verify clean checkout; review workflow/path dependencies; check CI for the release commit with explicit skips; do not claim the archived experiments were rerun; confirm release tag and publish as prerelease. Paper V remains in preparation and should not be described as a published result or fully validated final matrix. Existing CI evidence applies to its original commits only. No production kernel loader or general-purpose translation claim.
