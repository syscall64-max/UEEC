# Local-only testing migration

2026-12-12. Draft migration of main workflow definitions; historical branches remain untouched.

All six workflows are manual-dispatch only and target the UEEC-labelled Linux x64 self-hosted runner. Native and FPGA jobs check preinstalled tools instead of installing host packages. AVR, extended CI and cross-architecture jobs are explicitly disabled pending safe local adaptation; their old command bodies are retained for review, including cloud-specific cleanup and provisioning commands. Research CI retains its existing commands. No tests have been executed. Do not dispatch legacy workflows from other branches. Review all commands before enabling blocked jobs. This branch does not enforce the policy on main or historical refs until integration/repository-level controls are applied.

## Second migration checkpoint

Removed automatic package installation, hosted-runner system cleanup, RV32 toolchain provisioning and automatic QEMU downloads/builds from the five blocked jobs. AVR uses preinstalled native host dependencies instead of the Debian container; exact host dependency and behavior equivalence are unverified. RV32 requires a separately approved preinstalled toolchain. Extended CI requires preinstalled QEMU ARM 10.0.3 to preserve the original version constraint. All five job gates remain disabled pending transitive Makefile/script audit, runner label verification and explicit local validation. No validation builds or tests run. Historical refs and main remain unchanged.

## Third migration checkpoint — targeted transitive audit

- Reviewed 17 Makefiles and scripts selected from the blocked workflows, then inspected STM32 runtime selection, Shell Code makefile and four network server implementations. This is a targeted audit, not exhaustive certification of every executable or dependency.
- STM32 run_stm32.py automatically installs a pinned portable Renode runtime if neither RENODE nor a PATH executable is supplied. Stage 15 CI preflight now requires an executable already present and exports its resolved absolute path through GITHUB_ENV, preventing that fallback in the subsequent test step. Source behavior and historical files are unchanged.
- Shell Code makefile contains an explicit install target, but its selected test targets do not depend on install. Never invoke the install target without author approval.
- Inspected Stage 10 and 13 C servers and Stage 19 and 20 Python servers: default binding is loopback (127.0.0.1). Stage 10 workflow still uses fixed port 9443; check local availability before enabling.
- RV32 remains dependent on preinstalled /opt/riscv32 binaries. Extended native compilation retains the QEMU ARM 10.0.3 constraint. AVR native dependencies remain unverified against the previous container environment.
- All five previously blocked jobs remain disabled until local dependency checks and remaining transitive review are complete. No tests or builds executed. No source or format changes.
