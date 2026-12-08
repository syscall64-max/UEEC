/* Independent memory probe: blink only after all checks succeed. */
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include <util/delay.h>
#include <stdint.h>

static volatile uint8_t ram[RAMEND-RAMSTART+1-128];
static volatile uint8_t initialized = 0xA5;
static const uint8_t flash_pattern[] PROGMEM = {0x00,0x55,0xAA,0xFF};
static uint8_t stack_probe(uint8_t n) __attribute__((noinline));
static uint8_t stack_probe(uint8_t n) {
    volatile uint8_t local[8];
    local[0]=n;
    if(n) return (uint8_t)(stack_probe(n-1)+local[0]);
    return local[0];
}
static volatile uint8_t interrupt_seen;
#if defined(TIM0_COMPA_vect)
ISR(TIM0_COMPA_vect) { interrupt_seen=1; }
#else
ISR(TIMER0_COMPA_vect) { interrupt_seen=1; }
#endif
int main(void) {
    if(initialized!=0xA5 || stack_probe(5)!=15) return 1;
    for(uint16_t i=0;i<sizeof(ram);i++) if(ram[i]!=0) return 2;
    for(uint16_t i=0;i<sizeof(ram);i++) ram[i]=(uint8_t)(i^0xA5);
    for(uint16_t i=0;i<sizeof(ram);i++) if(ram[i]!=(uint8_t)(i^0xA5)) return 3;
    for(uint8_t i=0;i<4;i++) if(pgm_read_byte(&flash_pattern[i])!=(uint8_t)(i*85U)) return 4;
    for(uint16_t i=0;i<=E2END;i++) {
        uint8_t *p=(uint8_t *)(uintptr_t)i;
        uint8_t old=eeprom_read_byte(p);
        eeprom_write_byte(p,0x55);
        if(eeprom_read_byte(p)!=0x55) return 5;
        eeprom_write_byte(p,0xAA);
        if(eeprom_read_byte(p)!=0xAA) return 6;
        eeprom_write_byte(p,old);
        if(eeprom_read_byte(p)!=old) return 7;
    }
    /* Exercise status and extended address registers without disturbing startup. */
    uint8_t saved=SREG;
    SREG=0x35;
    uint8_t observed=SREG;
    SREG=saved;
    if(observed!=0x35) return 8;
#ifdef RAMPZ
    uint8_t rz=RAMPZ;
    RAMPZ=1;
    if(RAMPZ!=1) return 9;
    RAMPZ=rz;
    /* Unprogrammed upper Flash is erased; probe both sides of 64 KiB. */
    if(pgm_read_byte_far(0x10000UL)!=0xFF) return 10;
    if(pgm_read_byte_far((uint32_t)FLASHEND)!=0xFF) return 11;
#endif
#ifdef EIND
    uint8_t ei=EIND;
    EIND=1;
    if(EIND!=1) return 12;
    EIND=ei;
#endif
    /* Exercise each GPR with complementary patterns, preserving ABI state. */
    uint8_t bad;
    __asm__ volatile("push r0\n\tpush r16\n\tldi r16, 85\n\tmov r0, r16\n\tldi r16, 170\n\tmov r16, r0\n\tcpi r16, 85\n\tpop r16\n\tpop r0\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r0\n\tpush r16\n\tldi r16, 170\n\tmov r0, r16\n\tldi r16, 85\n\tmov r16, r0\n\tcpi r16, 170\n\tpop r16\n\tpop r0\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r1\n\tpush r16\n\tldi r16, 85\n\tmov r1, r16\n\tldi r16, 170\n\tmov r16, r1\n\tcpi r16, 85\n\tpop r16\n\tpop r1\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r1\n\tpush r16\n\tldi r16, 170\n\tmov r1, r16\n\tldi r16, 85\n\tmov r16, r1\n\tcpi r16, 170\n\tpop r16\n\tpop r1\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r2\n\tpush r16\n\tldi r16, 85\n\tmov r2, r16\n\tldi r16, 170\n\tmov r16, r2\n\tcpi r16, 85\n\tpop r16\n\tpop r2\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r2\n\tpush r16\n\tldi r16, 170\n\tmov r2, r16\n\tldi r16, 85\n\tmov r16, r2\n\tcpi r16, 170\n\tpop r16\n\tpop r2\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r3\n\tpush r16\n\tldi r16, 85\n\tmov r3, r16\n\tldi r16, 170\n\tmov r16, r3\n\tcpi r16, 85\n\tpop r16\n\tpop r3\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r3\n\tpush r16\n\tldi r16, 170\n\tmov r3, r16\n\tldi r16, 85\n\tmov r16, r3\n\tcpi r16, 170\n\tpop r16\n\tpop r3\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r4\n\tpush r16\n\tldi r16, 85\n\tmov r4, r16\n\tldi r16, 170\n\tmov r16, r4\n\tcpi r16, 85\n\tpop r16\n\tpop r4\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r4\n\tpush r16\n\tldi r16, 170\n\tmov r4, r16\n\tldi r16, 85\n\tmov r16, r4\n\tcpi r16, 170\n\tpop r16\n\tpop r4\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r5\n\tpush r16\n\tldi r16, 85\n\tmov r5, r16\n\tldi r16, 170\n\tmov r16, r5\n\tcpi r16, 85\n\tpop r16\n\tpop r5\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r5\n\tpush r16\n\tldi r16, 170\n\tmov r5, r16\n\tldi r16, 85\n\tmov r16, r5\n\tcpi r16, 170\n\tpop r16\n\tpop r5\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r6\n\tpush r16\n\tldi r16, 85\n\tmov r6, r16\n\tldi r16, 170\n\tmov r16, r6\n\tcpi r16, 85\n\tpop r16\n\tpop r6\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r6\n\tpush r16\n\tldi r16, 170\n\tmov r6, r16\n\tldi r16, 85\n\tmov r16, r6\n\tcpi r16, 170\n\tpop r16\n\tpop r6\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r7\n\tpush r16\n\tldi r16, 85\n\tmov r7, r16\n\tldi r16, 170\n\tmov r16, r7\n\tcpi r16, 85\n\tpop r16\n\tpop r7\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r7\n\tpush r16\n\tldi r16, 170\n\tmov r7, r16\n\tldi r16, 85\n\tmov r16, r7\n\tcpi r16, 170\n\tpop r16\n\tpop r7\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r8\n\tpush r16\n\tldi r16, 85\n\tmov r8, r16\n\tldi r16, 170\n\tmov r16, r8\n\tcpi r16, 85\n\tpop r16\n\tpop r8\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r8\n\tpush r16\n\tldi r16, 170\n\tmov r8, r16\n\tldi r16, 85\n\tmov r16, r8\n\tcpi r16, 170\n\tpop r16\n\tpop r8\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r9\n\tpush r16\n\tldi r16, 85\n\tmov r9, r16\n\tldi r16, 170\n\tmov r16, r9\n\tcpi r16, 85\n\tpop r16\n\tpop r9\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r9\n\tpush r16\n\tldi r16, 170\n\tmov r9, r16\n\tldi r16, 85\n\tmov r16, r9\n\tcpi r16, 170\n\tpop r16\n\tpop r9\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r10\n\tpush r16\n\tldi r16, 85\n\tmov r10, r16\n\tldi r16, 170\n\tmov r16, r10\n\tcpi r16, 85\n\tpop r16\n\tpop r10\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r10\n\tpush r16\n\tldi r16, 170\n\tmov r10, r16\n\tldi r16, 85\n\tmov r16, r10\n\tcpi r16, 170\n\tpop r16\n\tpop r10\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r11\n\tpush r16\n\tldi r16, 85\n\tmov r11, r16\n\tldi r16, 170\n\tmov r16, r11\n\tcpi r16, 85\n\tpop r16\n\tpop r11\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r11\n\tpush r16\n\tldi r16, 170\n\tmov r11, r16\n\tldi r16, 85\n\tmov r16, r11\n\tcpi r16, 170\n\tpop r16\n\tpop r11\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r12\n\tpush r16\n\tldi r16, 85\n\tmov r12, r16\n\tldi r16, 170\n\tmov r16, r12\n\tcpi r16, 85\n\tpop r16\n\tpop r12\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r12\n\tpush r16\n\tldi r16, 170\n\tmov r12, r16\n\tldi r16, 85\n\tmov r16, r12\n\tcpi r16, 170\n\tpop r16\n\tpop r12\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r13\n\tpush r16\n\tldi r16, 85\n\tmov r13, r16\n\tldi r16, 170\n\tmov r16, r13\n\tcpi r16, 85\n\tpop r16\n\tpop r13\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r13\n\tpush r16\n\tldi r16, 170\n\tmov r13, r16\n\tldi r16, 85\n\tmov r16, r13\n\tcpi r16, 170\n\tpop r16\n\tpop r13\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r14\n\tpush r16\n\tldi r16, 85\n\tmov r14, r16\n\tldi r16, 170\n\tmov r16, r14\n\tcpi r16, 85\n\tpop r16\n\tpop r14\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r14\n\tpush r16\n\tldi r16, 170\n\tmov r14, r16\n\tldi r16, 85\n\tmov r16, r14\n\tcpi r16, 170\n\tpop r16\n\tpop r14\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r15\n\tpush r16\n\tldi r16, 85\n\tmov r15, r16\n\tldi r16, 170\n\tmov r16, r15\n\tcpi r16, 85\n\tpop r16\n\tpop r15\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r15\n\tpush r16\n\tldi r16, 170\n\tmov r15, r16\n\tldi r16, 85\n\tmov r16, r15\n\tcpi r16, 170\n\tpop r16\n\tpop r15\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r16\n\tpush r17\n\tldi r17, 85\n\tmov r16, r17\n\tldi r17, 170\n\tmov r17, r16\n\tcpi r17, 85\n\tpop r17\n\tpop r16\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r16\n\tpush r17\n\tldi r17, 170\n\tmov r16, r17\n\tldi r17, 85\n\tmov r17, r16\n\tcpi r17, 170\n\tpop r17\n\tpop r16\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r17\n\tpush r16\n\tldi r16, 85\n\tmov r17, r16\n\tldi r16, 170\n\tmov r16, r17\n\tcpi r16, 85\n\tpop r16\n\tpop r17\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r17\n\tpush r16\n\tldi r16, 170\n\tmov r17, r16\n\tldi r16, 85\n\tmov r16, r17\n\tcpi r16, 170\n\tpop r16\n\tpop r17\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r18\n\tpush r16\n\tldi r16, 85\n\tmov r18, r16\n\tldi r16, 170\n\tmov r16, r18\n\tcpi r16, 85\n\tpop r16\n\tpop r18\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r18\n\tpush r16\n\tldi r16, 170\n\tmov r18, r16\n\tldi r16, 85\n\tmov r16, r18\n\tcpi r16, 170\n\tpop r16\n\tpop r18\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r19\n\tpush r16\n\tldi r16, 85\n\tmov r19, r16\n\tldi r16, 170\n\tmov r16, r19\n\tcpi r16, 85\n\tpop r16\n\tpop r19\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r19\n\tpush r16\n\tldi r16, 170\n\tmov r19, r16\n\tldi r16, 85\n\tmov r16, r19\n\tcpi r16, 170\n\tpop r16\n\tpop r19\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r20\n\tpush r16\n\tldi r16, 85\n\tmov r20, r16\n\tldi r16, 170\n\tmov r16, r20\n\tcpi r16, 85\n\tpop r16\n\tpop r20\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r20\n\tpush r16\n\tldi r16, 170\n\tmov r20, r16\n\tldi r16, 85\n\tmov r16, r20\n\tcpi r16, 170\n\tpop r16\n\tpop r20\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r21\n\tpush r16\n\tldi r16, 85\n\tmov r21, r16\n\tldi r16, 170\n\tmov r16, r21\n\tcpi r16, 85\n\tpop r16\n\tpop r21\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r21\n\tpush r16\n\tldi r16, 170\n\tmov r21, r16\n\tldi r16, 85\n\tmov r16, r21\n\tcpi r16, 170\n\tpop r16\n\tpop r21\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r22\n\tpush r16\n\tldi r16, 85\n\tmov r22, r16\n\tldi r16, 170\n\tmov r16, r22\n\tcpi r16, 85\n\tpop r16\n\tpop r22\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r22\n\tpush r16\n\tldi r16, 170\n\tmov r22, r16\n\tldi r16, 85\n\tmov r16, r22\n\tcpi r16, 170\n\tpop r16\n\tpop r22\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r23\n\tpush r16\n\tldi r16, 85\n\tmov r23, r16\n\tldi r16, 170\n\tmov r16, r23\n\tcpi r16, 85\n\tpop r16\n\tpop r23\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r23\n\tpush r16\n\tldi r16, 170\n\tmov r23, r16\n\tldi r16, 85\n\tmov r16, r23\n\tcpi r16, 170\n\tpop r16\n\tpop r23\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r24\n\tpush r16\n\tldi r16, 85\n\tmov r24, r16\n\tldi r16, 170\n\tmov r16, r24\n\tcpi r16, 85\n\tpop r16\n\tpop r24\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r24\n\tpush r16\n\tldi r16, 170\n\tmov r24, r16\n\tldi r16, 85\n\tmov r16, r24\n\tcpi r16, 170\n\tpop r16\n\tpop r24\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r25\n\tpush r16\n\tldi r16, 85\n\tmov r25, r16\n\tldi r16, 170\n\tmov r16, r25\n\tcpi r16, 85\n\tpop r16\n\tpop r25\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r25\n\tpush r16\n\tldi r16, 170\n\tmov r25, r16\n\tldi r16, 85\n\tmov r16, r25\n\tcpi r16, 170\n\tpop r16\n\tpop r25\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r26\n\tpush r16\n\tldi r16, 85\n\tmov r26, r16\n\tldi r16, 170\n\tmov r16, r26\n\tcpi r16, 85\n\tpop r16\n\tpop r26\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r26\n\tpush r16\n\tldi r16, 170\n\tmov r26, r16\n\tldi r16, 85\n\tmov r16, r26\n\tcpi r16, 170\n\tpop r16\n\tpop r26\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r27\n\tpush r16\n\tldi r16, 85\n\tmov r27, r16\n\tldi r16, 170\n\tmov r16, r27\n\tcpi r16, 85\n\tpop r16\n\tpop r27\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r27\n\tpush r16\n\tldi r16, 170\n\tmov r27, r16\n\tldi r16, 85\n\tmov r16, r27\n\tcpi r16, 170\n\tpop r16\n\tpop r27\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r28\n\tpush r16\n\tldi r16, 85\n\tmov r28, r16\n\tldi r16, 170\n\tmov r16, r28\n\tcpi r16, 85\n\tpop r16\n\tpop r28\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r28\n\tpush r16\n\tldi r16, 170\n\tmov r28, r16\n\tldi r16, 85\n\tmov r16, r28\n\tcpi r16, 170\n\tpop r16\n\tpop r28\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r29\n\tpush r16\n\tldi r16, 85\n\tmov r29, r16\n\tldi r16, 170\n\tmov r16, r29\n\tcpi r16, 85\n\tpop r16\n\tpop r29\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r29\n\tpush r16\n\tldi r16, 170\n\tmov r29, r16\n\tldi r16, 85\n\tmov r16, r29\n\tcpi r16, 170\n\tpop r16\n\tpop r29\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r30\n\tpush r16\n\tldi r16, 85\n\tmov r30, r16\n\tldi r16, 170\n\tmov r16, r30\n\tcpi r16, 85\n\tpop r16\n\tpop r30\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r30\n\tpush r16\n\tldi r16, 170\n\tmov r30, r16\n\tldi r16, 85\n\tmov r16, r30\n\tcpi r16, 170\n\tpop r16\n\tpop r30\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r31\n\tpush r16\n\tldi r16, 85\n\tmov r31, r16\n\tldi r16, 170\n\tmov r16, r31\n\tcpi r16, 85\n\tpop r16\n\tpop r31\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    __asm__ volatile("push r31\n\tpush r16\n\tldi r16, 170\n\tmov r31, r16\n\tldi r16, 85\n\tmov r16, r31\n\tcpi r16, 170\n\tpop r16\n\tpop r31\n\tldi %0, 0\n\tbreq 1f\n\tldi %0, 1\n1:" : "=d"(bad) : : "cc", "memory");
    if(bad) return 13;
    /* Read every Flash byte twice, including extended addresses. */
    uint32_t hash1=0, hash2=0;
    for(uint32_t a=0;a<=(uint32_t)FLASHEND;a++) {
#ifdef RAMPZ
        hash1=hash1*33U+pgm_read_byte_far(a);
#else
        hash1=hash1*33U+pgm_read_byte_near(a);
#endif
    }
    for(uint32_t a=0;a<=(uint32_t)FLASHEND;a++) {
#ifdef RAMPZ
        hash2=hash2*33U+pgm_read_byte_far(a);
#else
        hash2=hash2*33U+pgm_read_byte_near(a);
#endif
    }
    if(hash1!=hash2) return 14;
    /* Verify stack pointer movement and restoration across a push/pop. */
    uint16_t sp_before=SP;
    uint16_t sp_during;
    __asm__ volatile("push r0\n\tin %A0, __SP_L__\n\tin %B0, __SP_H__\n\tpop r0" : "=&r"(sp_during) : : "memory");
    if(sp_before < RAMSTART || sp_before > RAMEND || sp_during != sp_before-1 || SP != sp_before) return 15;
    /* Timer interrupt must execute and return to the interrupted code. */
    TCCR0A=_BV(WGM01);
    OCR0A=100;
    TCNT0=0;
#ifdef TIMSK0
    TIMSK0 |= _BV(OCIE0A);
#else
    TIMSK |= _BV(OCIE0A);
#endif
    TCCR0B=_BV(CS01);
    sei();
    for(uint16_t wait=0;wait<10000 && !interrupt_seen;wait++) __asm__ volatile("nop");
    cli();
    TCCR0B=0;
    if(!interrupt_seen) return 16;
    /* Exercise both SRAM endpoints with the stack temporarily relocated.
       No C code or calls while SP is relocated; restore overwritten bytes. */
    uint8_t stack_bad;
    __asm__ volatile(
        "in r18, __SP_L__\n\tin r19, __SP_H__\n\t"
        "ldi r30, lo8(%1)\n\tldi r31, hi8(%1)\n\t"
        "ld r20, Z\n\tout __SP_H__, r31\n\tout __SP_L__, r30\n\t"
        "ldi r21, 0xA5\n\tpush r21\n\tpop r22\n\t"
        "out __SP_H__, r19\n\tout __SP_L__, r18\n\tst Z, r20\n\t"
        "ldi %0, 0\n\tcp r21, r22\n\tbreq 1f\n\tldi %0, 1\n1:"
        : "=&d"(stack_bad) : "n"(RAMSTART) : "r18","r19","r20","r21","r22","r30","r31","cc","memory");
    if(stack_bad) return 17;
    __asm__ volatile(
        "in r18, __SP_L__\n\tin r19, __SP_H__\n\t"
        "ldi r30, lo8(%1)\n\tldi r31, hi8(%1)\n\t"
        "ld r20, Z\n\tout __SP_H__, r31\n\tout __SP_L__, r30\n\t"
        "ldi r21, 0xA5\n\tpush r21\n\tpop r22\n\t"
        "out __SP_H__, r19\n\tout __SP_L__, r18\n\tst Z, r20\n\t"
        "ldi %0, 0\n\tcp r21, r22\n\tbreq 1f\n\tldi %0, 1\n1:"
        : "=&d"(stack_bad) : "n"(RAMEND) : "r18","r19","r20","r21","r22","r30","r31","cc","memory");
    if(stack_bad) return 18;
    DDRB |= _BV(LED_BIT);
    for(;;) { PORTB ^= _BV(LED_BIT); _delay_ms(100); }
}
