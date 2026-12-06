#include "core.h"

/* ================= PRE-BOOT SELF TEST =================
   Blink every light one by one, drive all servos to closed,
   then show all reds. Compiled only with -DTEST_BUILD.     */
#ifdef TEST_BUILD


static inline void preboot_test(void)
{
    /* 1. blink each light (R->Y->G) one by one */
    for (uint8_t p = 1U; p <= NUM_PHASES; p++) {
        light_set(p, 'R'); delay_milliseconds(300);
        light_set(p, 'Y'); delay_milliseconds(300);
        light_set(p, 'G'); delay_milliseconds(300);
        light_set(p, 0  ); 
    }

    /* 2. all servos to closed state */
    gates_all_closed_boot();

    /* 3. all reds on, hold to confirm */
    for (uint8_t p = 1U; p <= NUM_PHASES; p++) light_set(p, 'R');
    delay_seconds(2);

    /* 4. visual end marker: all reds blink 3 times */
    for (uint8_t n = 0; n < 3U; n++) {
        lights_all_off();        delay_milliseconds(400);
        for (uint8_t p = 1U; p <= NUM_PHASES; p++) light_set(p, 'R');
        delay_milliseconds(400);
    }
    lights_all_off();
}

#else

static inline void preboot_test(void) { }   /* no-op in normal build */

#endif /* TEST_BUILD */

/* ================= MAIN ================= */

int main(void)
{
    init_io();
    core_init();
    preboot_test();

    uint8_t counter = 1U;
    #ifdef TEST_BUILD
    log_msg("starting loop...\n");
    #endif
    for (;;) {
        traffic_allow(counter);      /* full cycle for phase `counter` */

        counter++;
        if (counter > NUM_PHASES) counter = 1U;
    }

    return 0;   /* never reached */
}