#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    // Set pins D2 (PD2), D3 (PD3), and D4 (PD4) as outputs
    // PD2, PD3, and PD4 correspond to digital pins 2, 3, and 4 on the Arduino UNO
    DDRD |= (1 << PD2) | (1 << PD3) | (1 << PD4);

    while (1) {
        // Turn D2 ON, others OFF
        PORTD = (1 << PD2);
        _delay_ms(1000);

        // Turn D3 ON, others OFF
        PORTD = (1 << PD3);
        _delay_ms(1000);

        // Turn D4 ON, others OFF
        PORTD = (1 << PD4);
        _delay_ms(1000);
    }
}