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
    DDRB |= _BV(LED_BIT);
    for(;;) { PORTB ^= _BV(LED_BIT); _delay_ms(BLINK_HALF_PERIOD_MS); }
}
