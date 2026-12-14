# AVR virtual proof of concept — Stage 1

2026-12-08. [CI run 48092571291](https://github.com/syscall64-max/UEEC/actions/runs/48092571291), commit `3493d9b0e15080a1bd70fbed6a384b59ccf4449a`: all six jobs passed. This report extends the historical VALIDATION.md baseline.

- 94 normal and 94 sanitizer checks; host leak detection enabled, external simavr uninstrumented.
- Three MCU profiles: ATtiny85, ATmega328P, ATmega2560. Priority selection, reset, SH16/32/64, both byte orders.
- Full virtual Flash image and erased tail verified; firmware reads Flash twice. SRAM arrays 384/1920/8064 bytes, stack endpoints, initialized and zero-initialized data, every EEPROM address, 32 GPRs with two patterns, SREG, SP, timer interrupt.
- ATmega2560 high Flash data at 0x10000 and code at 0x20000, EICALL/EIJMP and return, SH32.

Limits: virtual proof of concept, not exhaustive ISA/peripheral validation, not full destructive SRAM or full-capacity programmed Flash testing, not physical hardware or fuse/programmer validation. EEPROM writes are simulated firmware operations.
