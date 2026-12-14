# Local test commands

Run from the 01_Exit directory on the owner's Ubuntu machine.

- make all: all current host metadata suites, strict and ASan/UBSan.
- make x86-64: same suites with native x86-64 host check.
- make test / make sanitize: individual configurations.
- make clean: remove abandoned .ueec-test.* directories only, when no tests are running.
- make help: command summary.

Every run creates a unique temporary directory and removes it on normal
completion, test failure or handled interruption. SIGKILL/power loss may
leave a directory for make clean. Sources and Results are not removed.
Other architecture target names are reserved and fail explicitly until
cross/native execution tests exist. The current structural suite checks
all 12 CPU metadata IDs, not actual execution on 12 CPUs. No hosted CI.
