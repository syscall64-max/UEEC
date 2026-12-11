# Reproduction

Use a dedicated, authorized physical x86-64 Linux runner, named UEEC and configured as self-hosted, Linux, X64. The workflows explicitly check runner name and environment; do not run on GitHub-hosted compute. No host package installation or shutdown is required by the NPU experimental workflows.

## Fixed inputs

- Virtual platform image: `nvdla/vp@sha256:3c6e810dcc0ebf3321c01c47828a8bbf51cf12c515618d9176130f8f93d5d874`. It must already exist locally; workflows use `--pull never`.
- Model inputs: minos-computing/minos-computing.github.io commit 4d58e449e51afc180b4c7556717fdb1874d58539, tutorial code 40 nvdla/mnist, prototxt and caffemodel.
- Digits: NVIDIA nvdla/sw commit 79538ba1b52b040a4a4645f630e457fa01839e90, regression/images/digits.
- Tools: Docker, Python 3, GCC x86-64, aarch64-linux-gnu-gcc, readelf, nm, curl. Runtime/driver from pinned image. No guest compiler required.
- Use the tested experiment commit in the run index for the corresponding workflow. Do not alter the core format or infer compatibility with a different runtime image.

## Run

The workflow files are executable specifications. Inspect the intended workflow and rerun an existing historical workflow only on the dedicated runner, or use a compatible GitHub workflow dispatch with the experiment branch if available. For a manual reproduction, follow the workflow's shell and Python sections in sequence on the authorized local machine. Preserve the pinned fixtures and record all hashes. The branch-specific push triggers run only when the respective workflow file changes. Do not edit historical workflow files merely to reproduce the paper's data.

Final regression: .github/workflows/npu-stage12.yml at b567d673cf9a103cd18646ecacee2cdae78520e9. It compiles the adapter and host verifier, boots an isolated virtual platform, compiles the model, verifies baseline and selected outputs, rejects malformed containers before submission, and removes temporary fixtures. Container uses no network, dropped capabilities, resource limits and a read-only fixture mount. Downloading pinned source fixtures requires host network access.

## Acceptance

Compare DIMG headers, ten FP16 scores, output SHA-256 and bytes against same-run reference. Require a fresh positive IRQ delta per accepted inference and unchanged IRQ count for rejected selections. Confirm address difference equals section offset. Verify no intermediate .nvdla file remains in the working directory during direct tests. Validate every layout's recovered payload. Use the CSV/JSON evidence for comparisons; virtual addresses and interrupt counts may vary between runs. Do not use wall-clock simulation duration as physical accelerator performance.

The adapter is a research prototype; test only the locally generated fixture profile. Do not pass untrusted loadable bytes. The CLI's original read buffer must correspond to the mapped UEEC file. The device-level runtime can still copy/deserialise data internally.

## Archiving

Use run-index.json to locate the source job. Download raw job logs before expiration through GitHub Actions. Preserve original code snapshot, source inputs with hashes, log archives and redistribution license review before the Zenodo package. Existing curated evidence does not include all raw binaries or full terminal logs.
