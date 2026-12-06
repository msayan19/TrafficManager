#ifndef IO_DRIVER_H
#define IO_DRIVER_H

#include <avr/io.h>
#include <util/delay.h>
#include "log.h"

/* ---------------- PIN mapping (Uno R3) ---------------- */

#define L1_R 2U     // Digital 2  (light-post-1: Red)
#define L1_Y 3U     // Digital 3  (light-post-1: Yellow)
#define L1_G 4U     // Digital 4  (light-post-1: Green)

#define L2_R 5U     // Digital 5  (light-post-2: Red)
#define L2_Y 6U     // Digital 6  (light-post-2: Yellow)
#define L2_G 7U     // Digital 7  (light-post-2: Green)

#define L3_R 8U     // Digital 8  (light-post-3: Red)
#define L3_Y 9U     // Digital 9  (light-post-3: Yellow)
#define L3_G 10U    // Digital 10 (light-post-3: Green)

#define L4_R 11U    // Digital 11 (light-post-4: Red)
#define L4_Y 12U    // Digital 12 (light-post-4: Yellow)
#define L4_G 13U    // Digital 13 (light-post-4: Green)

#define SMOTOR1 14U // A0 (servo 1 / gate 1)
#define SMOTOR2 15U // A1 (servo 2 / gate 2)
#define SMOTOR3 16U // A2 (servo 3 / gate 3)
#define SMOTOR4 17U // A3 (servo 4 / gate 4)

#define OUT_HIGH 1
#define OUT_LOW  0

/* ---------------- low-level output ---------------- */

/* Initialize output pins: D2..D13, A0..A3 */
static inline void init_io(void)
{
    DDRD |= 0b11111100;  // D2..D7  (PD2..PD7)
    DDRB |= 0b00111111;  // D8..D13 (PB0..PB5)
    DDRC |= 0b00001111;  // A0..A3  (PC0..PC3)
    #ifdef TEST_BUILD
    log_msg("IO initalized\n");
    #endif
}

/* Set pin as output and write level. pin_no: Uno numbering
   (D0..D13 = 0..13, A0..A3 = 14..17)                              */
static inline void set_pin_output(uint8_t pin_no, uint8_t out)
{
    volatile uint8_t *ddr, *port;
    uint8_t bit;

    if (pin_no <= 7) {              // D0..D7  -> PORTD
        ddr = &DDRD;  port = &PORTD;  bit = pin_no;
    } else if (pin_no <= 13) {      // D8..D13 -> PORTB
        ddr = &DDRB;  port = &PORTB;  bit = pin_no - 8;
    } else if (pin_no <= 17) {      // A0..A3  -> PORTC
        ddr = &DDRC;  port = &PORTC;  bit = pin_no - 14;
    } else {
        return;                     // unsupported pin
    }

    uint8_t mask = 1 << bit;

    /* level first, so no LOW glitch on HIGH-start pins */
    if (out == OUT_HIGH) *port |=  mask;
    else                 *port &= ~mask;

    *ddr |= mask;                   // direction = output
}

/* ---------------- delays (loop-wrapped, overflow-safe) ---------------- */

static inline void delay_milliseconds(uint16_t msec)
{
    for (uint16_t m = 0; m < msec; m++)
        _delay_ms(1);
}

static inline void delay_seconds(uint16_t sec)
{
    for (uint16_t n = 0; n < sec; n++)
        delay_milliseconds(1000);
}

/* ---------------- servo primitives ---------------- */

#define SERVO_MIN_US    1000U   // calibrate to your servos
#define SERVO_MAX_US    2000U
#define SERVO_FRAME_MS  20U     // 50 Hz refresh

/* One servo pulse; call every ~20 ms while moving */
static inline void servo_pulse(uint8_t pin_no, uint16_t pulse_us)
{
    set_pin_output(pin_no, OUT_HIGH);
    
    while (pulse_us > 0) {
        _delay_us(1);
        pulse_us--;
    }
    
    set_pin_output(pin_no, OUT_LOW);
}

/* angle (0..180) -> pulse width in us */
static inline uint16_t servo_pulse_us(uint8_t angle)
{
    return SERVO_MIN_US
        + ((uint32_t)(SERVO_MAX_US - SERVO_MIN_US) * angle) / 180;
}

#endif /* IO_DRIVER_H */