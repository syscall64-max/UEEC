#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>
#include <stdint.h>
const uint8_t far_pattern[] __attribute__((section(".far_data"),used)) = {0x12,0xA5,0x5A,0xE7};
volatile uint8_t result;
void __attribute__((section(".far_code"),noinline,used)) far_function(void)
{
    result=0xA7;
}
int main(void)
{
    uint_farptr_t addr=pgm_get_far_address(far_pattern);
    if(addr<0x10000UL || pgm_read_byte_far(addr)!=0x12 ||
       pgm_read_byte_far(addr+1)!=0xA5 || pgm_read_byte_far(addr+2)!=0x5A ||
       pgm_read_byte_far(addr+3)!=0xE7) return 1;
    far_function();
    if(result!=0xA7) return 2;
    result=0;
    __asm__ volatile("ldi r30, lo8(pm(far_function))\n\t"
                     "ldi r31, hi8(pm(far_function))\n\t"
                     "ldi r18, hh8(pm(far_function))\n\t"
                     "out %0, r18\n\teicall\n\t"
                     "clr r18\n\tout %0, r18"
                     : : "I" (_SFR_IO_ADDR(EIND))
                     : "r18","r24","r30","r31","memory","cc");
    if(result!=0xA7) return 3;
    result=0;
    __asm__ volatile("ldi r30, lo8(pm(far_function))\n\t"
                     "ldi r31, hi8(pm(far_function))\n\t"
                     "ldi r18, hh8(pm(far_function))\n\t"
                     "out %0, r18\n\tcall 1f\n\trjmp 2f\n"
                     "1: eijmp\n"
                     "2: clr r18\n\tout %0, r18"
                     : : "I" (_SFR_IO_ADDR(EIND))
                     : "r18","r24","r30","r31","memory","cc");
    if(result!=0xA7) return 4;
    DDRB |= _BV(LED_BIT);
    for(;;) { PORTB ^= _BV(LED_BIT); _delay_ms(BLINK_HALF_PERIOD_MS); }
}
