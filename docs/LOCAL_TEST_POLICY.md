# Local-only testing migration

2026-12-12. Draft migration of main workflow definitions; historical branches remain untouched.

All six workflows are manual-dispatch only and target the UEEC-labelled Linux x64 self-hosted runner. Native and FPGA jobs check preinstalled tools instead of installing host packages. AVR, extended CI and cross-architecture jobs are explicitly disabled pending safe local adaptation; their old command bodies are retained for review, including cloud-specific cleanup and provisioning commands. Research CI retains its existing commands. No tests have been executed. Do not dispatch legacy workflows from other branches. Review all commands before enabling blocked jobs. This branch does not enforce the policy on main or historical refs until integration/repository-level controls are applied.

## Second migration checkpoint

Removed automatic package installation, hosted-runner system cleanup, RV32 toolchain provisioning and automatic QEMU downloads/builds from the five blocked jobs. AVR uses preinstalled native host dependencies instead of the Debian container; exact host dependency and behavior equivalence are unverified. RV32 requires a separately approved preinstalled toolchain. Extended CI requires preinstalled QEMU ARM 10.0.3 to preserve the original version constraint. All five job gates remain disabled pending transitive Makefile/script audit, runner label verification and explicit local validation. No validation builds or tests run. Historical refs and main remain unchanged.
