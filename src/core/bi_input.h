/*
 * DualShock 2 input: one pad on port 1, polled once per frame.
 */
#ifndef BI_INPUT_H
#define BI_INPUT_H

#include <tamtypes.h>

typedef struct {
    int connected;      /* pad refused to open */
    int state;          /* raw padGetState value */
    u16 pressed;        /* 1 bit per pressed button (already inverted) */
    int lx, ly;         /* left stick, -128 .. 127, 0 = centred */
    int rx, ry;         /* right stick */
    float move_x;       /* left stick with dead zone, -1 .. 1 */
    float move_y;
    float look_x;       /* right stick with dead zone, -1 .. 1 */
    float look_y;
} BiInput;

/* Loads the pad driver, opens port 1 slot 1. Returns 0 on success. */
int bi_input_init(void);

/* Reads the pad and fills *out. Also retries a disconnected pad. */
void bi_input_poll(BiInput *out);

/* Human readable pad state ("STABLE", "DISCONN", ...). */
const char *bi_input_state_name(int state);

/* Appends pressed button names ("X O R1") into buf. */
void bi_input_button_names(const BiInput *in, char *buf, int buf_size);

#endif /* BI_INPUT_H */
