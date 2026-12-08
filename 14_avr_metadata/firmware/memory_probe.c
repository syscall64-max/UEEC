/* Independent memory probe: blink only after all checks succeed. */
#include <avr/io.h>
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
    DDRB |= _BV(LED_BIT);
    for(;;) { PORTB ^= _BV(LED_BIT); _delay_ms(100); }
}
