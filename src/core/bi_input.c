/*
 * DualShock 2 input polling.
 *
 * padButtonStatus.btns is active-low, so it is inverted into "pressed".
 * A disconnected pad is retried every frame instead of failing the boot.
 */
#include <stdio.h>
#include <string.h>
#include <libpad.h>

#include "bi_input.h"

#define BI_ANALOG_DEADZONE 24
#define BI_ANALOG_RANGE 100.0f

static unsigned char pad_buf[256] __attribute__((aligned(64)));
static int pad_open;

static int open_pad(void)
{
    if (padPortOpen(0, 0, pad_buf) == 0) {
        return 0;
    }
    pad_open = 1;
    return 1;
}

int bi_input_init(void)
{
    if (padInit(0) == 0) {
        printf("input: padInit failed\n");
        return -1;
    }
    if (!open_pad()) {
        printf("input: padPortOpen failed (pad will be retried)\n");
        return -1;
    }
    return 0;
}

static float apply_deadzone(int value)
{
    float scaled;

    if (value > -BI_ANALOG_DEADZONE && value < BI_ANALOG_DEADZONE) {
        return 0.0f;
    }
    scaled = (float)value / BI_ANALOG_RANGE;
    if (scaled < -1.0f) {
        scaled = -1.0f;
    } else if (scaled > 1.0f) {
        scaled = 1.0f;
    }
    return scaled;
}

static void clear_input(BiInput *out)
{
    memset(out, 0, sizeof(*out));
    out->state = PAD_STATE_DISCONN;
}

void bi_input_poll(BiInput *out)
{
    struct padButtonStatus pad;
    int state;

    clear_input(out);
    state = padGetState(0, 0);
    out->state = state;

    if (state == PAD_STATE_DISCONN) {
        pad_open = 0;
        open_pad();
        return;
    }

    if (state != PAD_STATE_STABLE) {
        return;
    }

    if (padRead(0, 0, &pad) == 0) {
        return;
    }

    out->connected = 1;
    out->pressed = (u16)(~pad.btns);
    out->lx = (int)pad.ljoy_h - 128;
    out->ly = (int)pad.ljoy_v - 128;
    out->rx = (int)pad.rjoy_h - 128;
    out->ry = (int)pad.rjoy_v - 128;
    out->move_x = apply_deadzone(out->lx);
    out->move_y = apply_deadzone(out->ly);
    out->look_x = apply_deadzone(out->rx);
    out->look_y = apply_deadzone(out->ry);
}

const char *bi_input_state_name(int state)
{
    switch (state) {
    case PAD_STATE_DISCONN: return "DISCONNECTED";
    case PAD_STATE_FINDPAD: return "SEARCHING";
    case PAD_STATE_FINDCTP1: return "SEARCHING";
    case PAD_STATE_EXECCMD: return "CONFIGURING";
    case PAD_STATE_STABLE: return "STABLE";
    case PAD_STATE_ERROR: return "ERROR";
    default: return "UNKNOWN";
    }
}

void bi_input_button_names(const BiInput *in, char *buf, int buf_size)
{
    static const struct {
        u16 mask;
        const char *name;
    } names[] = {
        {PAD_UP, "UP"},     {PAD_DOWN, "DOWN"},  {PAD_LEFT, "LEFT"},
        {PAD_RIGHT, "RIGHT"},{PAD_TRIANGLE, "TRI"},{PAD_CIRCLE, "CIR"},
        {PAD_CROSS, "X"},   {PAD_SQUARE, "SQR"}, {PAD_L1, "L1"},
        {PAD_R1, "R1"},     {PAD_L2, "L2"},      {PAD_R2, "R2"},
        {PAD_L3, "L3"},     {PAD_R3, "R3"},      {PAD_START, "START"},
        {PAD_SELECT, "SELECT"},
    };
    unsigned int i;
    int used = 0;

    if (buf_size <= 0) {
        return;
    }
    buf[0] = '\0';
    if (!in->connected) {
        snprintf(buf, (size_t)buf_size, "-");
        return;
    }

    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        if (in->pressed & names[i].mask) {
            int written = snprintf(buf + used, (size_t)(buf_size - used),
                                   "%s%s", used ? " " : "", names[i].name);
            if (written < 0 || written >= buf_size - used) {
                break;
            }
            used += written;
        }
    }
    if (used == 0) {
        snprintf(buf, (size_t)buf_size, "-");
    }
}
