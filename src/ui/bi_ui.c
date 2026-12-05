/*
 * Foundation screen for Milestone 1.
 *
 * Palette: deep navy panels, bone white text, gold accents - the visual
 * language the HUD will keep in later milestones.
 */
#include <stdio.h>

#include "bi_ui.h"
#include "bi_font.h"
#include "blood_island.h"

#define COL_BG_R 8
#define COL_BG_G 11
#define COL_BG_B 16

#define COL_PANEL_R 16
#define COL_PANEL_G 22
#define COL_PANEL_B 32

#define COL_BORDER_R 52
#define COL_BORDER_G 72
#define COL_BORDER_B 96

#define COL_TEXT_R 236
#define COL_TEXT_G 238
#define COL_TEXT_B 240

#define COL_MUTED_R 140
#define COL_MUTED_G 150
#define COL_MUTED_B 162

#define COL_GOLD_R 232
#define COL_GOLD_G 196
#define COL_GOLD_B 88

#define COL_OK_R 96
#define COL_OK_G 206
#define COL_OK_B 124

#define COL_FAIL_R 226
#define COL_FAIL_G 84
#define COL_FAIL_B 72

#define COL_WAIT_R 232
#define COL_WAIT_G 180
#define COL_WAIT_B 72

static const unsigned char col_muted[3] = {COL_MUTED_R, COL_MUTED_G, COL_MUTED_B};
static const unsigned char col_ok[3] = {COL_OK_R, COL_OK_G, COL_OK_B};
static const unsigned char col_fail[3] = {COL_FAIL_R, COL_FAIL_G, COL_FAIL_B};
static const unsigned char col_wait[3] = {COL_WAIT_R, COL_WAIT_G, COL_WAIT_B};

static void panel(BiGfx *gfx, int x0, int y0, int x1, int y1)
{
    bi_gfx_rect(gfx, x0, y0, x1, y1, COL_PANEL_R, COL_PANEL_G, COL_PANEL_B);
    bi_gfx_frame(gfx, x0, y0, x1, y1, 2, COL_BORDER_R, COL_BORDER_G, COL_BORDER_B);
}

static void check_row(BiGfx *gfx, int x0, int y, const char *label, int state)
{
    static const char *const names[] = {"WAIT", "OK", "FAIL"};
    const unsigned char *color = col_wait;

    if (state == 1) {
        color = col_ok;
    } else if (state == 2) {
        color = col_fail;
    }

    bi_gfx_text(gfx, x0, y, 2, COL_TEXT_R, COL_TEXT_G, COL_TEXT_B, label);
    bi_gfx_text_right(gfx, x0 + 252, y, 2, color[0], color[1], color[2],
                      names[state < 0 || state > 2 ? 0 : state]);
}

static void draw_header(BiGfx *gfx, unsigned int frames)
{
    int sweep_x;
    int i;

    /* Sunset band behind the title. */
    for (i = 0; i < 8; i++) {
        int y = 8 * i;
        bi_gfx_rect(gfx, 0, y, BI_SCREEN_WIDTH, y + 8,
                    10 + i * 2, 18 + i * 3, 30 + i * 4);
    }
    bi_gfx_rect(gfx, 0, 88, BI_SCREEN_WIDTH, 92, COL_GOLD_R, COL_GOLD_G, COL_GOLD_B);

    bi_gfx_text(gfx, 28, 14, 4, COL_GOLD_R, COL_GOLD_G, COL_GOLD_B, BI_TITLE);
    bi_gfx_text(gfx, 30, 58, 2, COL_TEXT_R, COL_TEXT_G, COL_TEXT_B,
                BI_MILESTONE_NAME " / MILESTONE 2");
    bi_gfx_text_right(gfx, BI_SCREEN_WIDTH - 28, 30, 2, COL_MUTED_R, COL_MUTED_G,
                      COL_MUTED_B, "PS2 NATIVE");
    bi_gfx_text_right(gfx, BI_SCREEN_WIDTH - 28, 48, 2, COL_MUTED_R, COL_MUTED_G,
                      COL_MUTED_B, "VERSION " BI_VERSION);

    /* Moving highlight proves the frame loop is alive. */
    sweep_x = (int)(frames * 7u) % (BI_SCREEN_WIDTH + 80) - 40;
    bi_gfx_rect(gfx, sweep_x, 88, sweep_x + 40, 92, 255, 236, 150);
}

static void draw_system_panel(BiGfx *gfx, const BiInput *input,
                              const BiBootStatus *boot, const BiUiStats *stats)
{
    int x = 24;
    int y = 112;

    panel(gfx, x, y, x + 288, y + 192);
    bi_gfx_text(gfx, x + 14, y + 12, 2, COL_GOLD_R, COL_GOLD_G, COL_GOLD_B,
                "SYSTEM CHECK");

    check_row(gfx, x + 14, y + 44, "EE CORE", 1);
    check_row(gfx, x + 14, y + 72, "GS VIDEO", stats->gfx_ok ? 1 : 2);
    check_row(gfx, x + 14, y + 100, "DMA PATH", stats->dma_ok ? 1 : 2);
    check_row(gfx, x + 14, y + 128, "SIO2/PADMAN",
              (boot->sio2man_ok && boot->padman_ok) ? 1 : 2);
    check_row(gfx, x + 14, y + 156, "PAD 1 LINK", input->connected ? 1 : 0);
}

static void draw_task_panel(BiGfx *gfx, const BiUiStats *stats)
{
    static const char *const tasks[] = {
        "CAMERA YAW/PITCH",
        "WALK / RUN",
        "CROUCH (L1)",
        "JUMP (X)",
        "STAMINA",
        "TERRAIN HEIGHT",
    };
    int x = 328;
    int y = 112;
    unsigned int i;

    panel(gfx, x, y, x + 288, y + 192);
    bi_gfx_text(gfx, x + 14, y + 12, 2, COL_GOLD_R, COL_GOLD_G, COL_GOLD_B,
                "MILESTONE 2 TASKS");

    for (i = 0; i < sizeof(tasks) / sizeof(tasks[0]); i++) {
        int row_y = y + 40 + (int)i * 24;
        bi_gfx_rect(gfx, x + 14, row_y, x + 22, row_y + 8,
                    COL_OK_R, COL_OK_G, COL_OK_B);
        bi_gfx_text(gfx, x + 30, row_y, 2, COL_TEXT_R, COL_TEXT_G, COL_TEXT_B,
                    tasks[i]);
    }
    (void)stats;
}

static void draw_controls_panel(BiGfx *gfx)
{
    int x = 24;
    int y = 316;

    panel(gfx, x, y, x + 288, y + 84);
    bi_gfx_text(gfx, x + 14, y + 10, 2, COL_GOLD_R, COL_GOLD_G, COL_GOLD_B,
                "CONTROLS");
    bi_gfx_text(gfx, x + 14, y + 34, 2, col_muted[0], col_muted[1], col_muted[2],
                "L STICK  MOVE");
    bi_gfx_text(gfx, x + 14, y + 54, 2, col_muted[0], col_muted[1], col_muted[2],
                "R STICK  LOOK");
    bi_gfx_text(gfx, x + 14, y + 74, 1, col_muted[0], col_muted[1], col_muted[2],
                "R1 SPRINT  L1 CROUCH  X JUMP");
}

static void draw_input_panel(BiGfx *gfx, const BiInput *input)
{
    char line[128];
    char buttons[64];
    int x = 328;
    int y = 316;

    panel(gfx, x, y, x + 288, y + 84);
    bi_gfx_text(gfx, x + 14, y + 10, 2, COL_GOLD_R, COL_GOLD_G, COL_GOLD_B,
                "CONTROLLER");

    snprintf(line, sizeof(line), "PAD 1 %s", bi_input_state_name(input->state));
    bi_gfx_text(gfx, x + 14, y + 34, 2, col_muted[0], col_muted[1], col_muted[2],
                line);

    bi_input_button_names(input, buttons, (int)sizeof(buttons));
    snprintf(line, sizeof(line), "BTN %s", buttons);
    bi_gfx_text(gfx, x + 14, y + 54, 2, COL_TEXT_R, COL_TEXT_G, COL_TEXT_B, line);
}

static void draw_footer(BiGfx *gfx, const BiUiStats *stats, const BiInput *input)
{
    char line[80];
    int whole_fps = (int)(stats->fps + 0.5f);
    int tenth = (int)((stats->fps - (float)whole_fps) * 10.0f);
    int uptime = (int)stats->uptime_seconds;

    if (tenth < 0) {
        tenth = -tenth;
    }

    bi_gfx_rect(gfx, 0, 414, BI_SCREEN_WIDTH, BI_SCREEN_HEIGHT,
                COL_BG_R, COL_BG_G, COL_BG_B);
    bi_gfx_rect(gfx, 0, 412, BI_SCREEN_WIDTH, 414, COL_BORDER_R, COL_BORDER_G,
                COL_BORDER_B);

    snprintf(line, sizeof(line), "FRAME %06u  FPS %02d.%d  UP %03dS  POS %03d,%03d  STA %03d",
             stats->frames, whole_fps, tenth, uptime,
             (int)stats->player_x, (int)stats->player_z, (int)stats->stamina);
    bi_gfx_text(gfx, 24, 428, 2, col_muted[0], col_muted[1], col_muted[2], line);

    snprintf(line, sizeof(line), "L %+04d,%+04d R %+04d,%+04d",
             input->lx, input->ly, input->rx, input->ry);
    bi_gfx_text_right(gfx, BI_SCREEN_WIDTH - 24, 428, 2, col_muted[0],
                      col_muted[1], col_muted[2], line);
}

void bi_ui_draw_foundation(BiGfx *gfx, const BiInput *input,
                           const BiBootStatus *boot, const BiUiStats *stats)
{
    draw_header(gfx, stats->frames);
    draw_system_panel(gfx, input, boot, stats);
    draw_task_panel(gfx, stats);
    draw_controls_panel(gfx);
    draw_input_panel(gfx, input);
    draw_footer(gfx, stats, input);
}
