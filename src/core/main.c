/*
 * BLOOD ISLAND - PlayStation 2 native entry point.
 *
 * Milestone 1: prove the toolchain, GS output, DMA path, DualShock 2 polling
 * and the frame loop on real PS2SDK libraries.
 */
#include <stdio.h>

#include "blood_island.h"
#include "bi_boot.h"
#include "bi_gfx.h"
#include "bi_input.h"
#include "bi_time.h"
#include "bi_ui.h"

int main(void)
{
    static BiGfx gfx;
    BiInput input;
    BiUiStats stats;
    u32 boot_ticks;
    u32 fps_window_start;
    unsigned int fps_frames = 0;
    int gfx_error;

    printf("\n%s %s - MILESTONE 1: %s\n", BI_TITLE, BI_VERSION, BI_MILESTONE_NAME);
    printf("Build " __DATE__ " " __TIME__ "\n");

    if (bi_boot_init() != 0) {
        printf("boot: continuing with degraded pad support\n");
    }

    bi_input_init();
    bi_time_init();

    gfx_error = bi_gfx_init(&gfx);
    if (gfx_error != 0) {
        printf("gfx: initialisation failed (%d)\n", gfx_error);
        return 1;
    }

    printf("gfx: %dx%d GS_PSM_32, packet %d qwords\n",
           BI_SCREEN_WIDTH, BI_SCREEN_HEIGHT, BI_GFX_PACKET_QWORDS);

    stats.fps = 0.0f;
    stats.uptime_seconds = 0.0f;
    stats.frames = 0;
    stats.gfx_ok = 1;
    stats.dma_ok = 1;

    boot_ticks = bi_time_ticks();
    fps_window_start = boot_ticks;

    while (1) {
        u32 now;

        bi_input_poll(&input);

        bi_gfx_frame_begin(&gfx, 8, 11, 16);
        bi_ui_draw_foundation(&gfx, &input, &bi_boot_status, &stats);
        bi_gfx_frame_end(&gfx);

        stats.frames++;
        fps_frames++;

        now = bi_time_ticks();
        stats.uptime_seconds = bi_time_seconds(boot_ticks, now);

        if (fps_frames >= 30) {
            float elapsed = bi_time_seconds(fps_window_start, now);
            if (elapsed > 0.0001f) {
                stats.fps = (float)fps_frames / elapsed;
            }
            fps_window_start = now;
            fps_frames = 0;
        }
    }

    bi_gfx_shutdown(&gfx);
    return 0;
}
