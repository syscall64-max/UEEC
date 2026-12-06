# Repository organization

The numbered directories 00–21 are historical self-contained implementation stages. Preserve their paths until a dependency and CI audit supports migration. `FORMAT_SPECIFICATION.md` is the current draft reference specification; `docs/` holds supporting technical notes, `scripts/` automation, `results/` historical measurements, and `research/` the publication catalogue. Georgian-language material remains in its existing directory.

## Future consolidation

1. Compare published source snapshots with the tracked stage code and document provenance.
2. Inventory duplicate implementations and build dependencies before choosing canonical source locations.
3. Propose source/test/tool migration in a separate PR; preserve historical evidence and links.
4. Run native and cross-architecture CI before merging. Do not delete branches or rewrite history as part of cleanup.
5. Prepare a release only after the source and evidence are reconciled.

The current catalog update does not relocate any source, change the format, or create a new software release.
