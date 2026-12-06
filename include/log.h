#include <avr/io.h>
#define BAUD 9600
#include <util/setbaud.h>


static inline void log_init(void) {
    // Configure baud rate using avr-libc setbaud helper
    UBRR0H = UBRRH_VALUE;
    UBRR0L = UBRRL_VALUE;

#ifdef USE_2X
    UCSR0A |= (1 << U2X0);
#else
    UCSR0A &= ~(1 << U2X0);
#endif

    // Enable Transmitter (TXEN0)
    UCSR0B = (1 << TXEN0);
    
    // Set frame format: 8 data bits, 1 stop bit, no parity (8N1)
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

static inline void log_msg(const char *msg) {
    while (*msg) {
        // Wait until the transmit data register is empty
        while (!(UCSR0A & (1 << UDRE0)));
        // Send the character
        UDR0 = *msg++;
    }
}