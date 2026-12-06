#ifndef CORE_H
#define CORE_H

#include "io_driver.h"

/* ---------------- gate (servo) engine ---------------- */

#define GATE_CLOSED_ANGLE  0U     // adjust to your mechanics
#define GATE_OPEN_ANGLE    150U
#define NUM_PHASES         4U

typedef struct {
    uint8_t pin;        // SMOTORx pin
    uint8_t cur_angle;  // current angle
    uint8_t tgt_angle;  // target angle
    uint8_t busy;       // 1 while moving
    uint8_t timer_ms;   // frame countdown
} gate_t;

static gate_t gate[NUM_PHASES];

/* one step of the pulse engine; call every ~1 ms */
static inline void gate_task(gate_t *g)
{
    if (!g->busy) return;
    if (g->timer_ms > 0) { g->timer_ms--; return; }
    g->timer_ms = SERVO_FRAME_MS;      // new 20 ms frame

    if      (g->cur_angle < g->tgt_angle) g->cur_angle++;
    else if (g->cur_angle > g->tgt_angle) g->cur_angle--;

    servo_pulse(g->pin, servo_pulse_us(g->cur_angle));

    if (g->cur_angle == g->tgt_angle)  g->busy = 0;   // job done -> stop
}

/* blocking: move one gate to target, then stop pulsing */
static inline void gate_move_blocking(uint8_t idx, uint8_t target)
{
    if (gate[idx].cur_angle == target && !gate[idx].busy) return;

    gate[idx].tgt_angle = target;
    gate[idx].busy      = 1;
    gate[idx].timer_ms  = SERVO_FRAME_MS;

    while (gate[idx].busy) {
        delay_milliseconds(1);
        gate_task(&gate[idx]);
    }
}

/* ---------------- traffic controller ---------------- */

static inline uint8_t R_of(uint8_t ph){ return (ph==1U)?L1_R:(ph==2U)?L2_R:(ph==3U)?L3_R:L4_R; }
static inline uint8_t Y_of(uint8_t ph){ return (ph==1U)?L1_Y:(ph==2U)?L2_Y:(ph==3U)?L3_Y:L4_Y; }
static inline uint8_t G_of(uint8_t ph){ return (ph==1U)?L1_G:(ph==2U)?L2_G:(ph==3U)?L3_G:L4_G; }
static inline uint8_t M_of(uint8_t ph){ return (ph==1U)?SMOTOR1:(ph==2U)?SMOTOR2:(ph==3U)?SMOTOR3:SMOTOR4; }

/* color: 'R', 'Y', 'G', or 0 for all-off */
static inline void light_set(uint8_t ph, char color)
{
    set_pin_output(R_of(ph), (color=='R') ? OUT_HIGH : OUT_LOW);
    set_pin_output(Y_of(ph), (color=='Y') ? OUT_HIGH : OUT_LOW);
    set_pin_output(G_of(ph), (color=='G') ? OUT_HIGH : OUT_LOW);
}

static inline void lights_all_off(void)
{
    for (uint8_t p = 1U; p <= NUM_PHASES; p++) light_set(p, 0);
}

static inline void core_init(void)
{
    for (uint8_t i = 0; i < NUM_PHASES; i++) {
        gate[i].pin       = M_of(i + 1U);
        gate[i].cur_angle = GATE_CLOSED_ANGLE;
        gate[i].busy      = 0;
        gate[i].timer_ms  = 0;
    }
}

/* ---------------- traffic controller (timing config) ---------------- */

#define STOP_TIME 5U   // seconds road holds RED after its green phase
#define GO_TIME   15U   // seconds road holds GREEN (gate open)
#define WAIT_TIME  7U   // seconds YELLOW warning before turning green

/* ... R_of/Y_of/G_of/M_of, light_set, lights_all_off unchanged ... */

/* core_init unchanged, plus: assume all servos start at closed */
static inline void gates_all_closed_boot(void)
{
    for (uint8_t i = 0; i < NUM_PHASES; i++)
        gate_move_blocking(i, GATE_CLOSED_ANGLE);
}

/* Phase 1..4:
   1. every other road -> RED (immediately)
   2. this road -> YELLOW for WAIT_TIME  (5 s pre-green warning)
   3. this road -> GREEN, gate opens, others' gates closed, GO_TIME
   4. this road -> RED, gate closes, holds STOP_TIME
   Returns after the full cycle for this phase.                      */
static inline void traffic_allow(uint8_t ph)
{
    if (ph < 1U || ph > NUM_PHASES) return;

    /* 1. all other roads red */
    for (uint8_t p = 1U; p <= NUM_PHASES; p++)
        if (p != ph) light_set(p, 'R');

    /* 2. pre-green yellow warning */
    light_set(ph, 'Y');
    delay_seconds(WAIT_TIME);

    /* 3. green: open this gate, close others */
    light_set(ph, 'G');
    for (uint8_t p = 1U; p <= NUM_PHASES; p++) {
        if (p == ph) gate_move_blocking(p - 1U, GATE_OPEN_ANGLE);
        else         gate_move_blocking(p - 1U, GATE_CLOSED_ANGLE);
    }
    delay_seconds(GO_TIME);

    /* 4. stop: red + gate closed */
    light_set(ph, 'R');
    gate_move_blocking(ph - 1U, GATE_CLOSED_ANGLE);
    delay_seconds(STOP_TIME);

    #ifdef TEST_BUILD
    log_msg("Traffic Allowed");
    #endif
}

#endif /* CORE_H */