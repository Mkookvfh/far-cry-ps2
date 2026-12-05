/*
 * BLOOD ISLAND - PlayStation 2 native entry point.
 *
 * Milestone 2: FPS foundation - camera, player movement, terrain height,
 * real z-buffer and an updated HUD.
 */
#include <stdio.h>
#include <draw.h>

#include "blood_island.h"
#include "bi_boot.h"
#include "bi_gfx.h"
#include "bi_input.h"
#include "bi_time.h"
#include "bi_ui.h"
#include "bi_player.h"
#include "bi_render.h"

int main(void)
{
    static BiGfx gfx;
    BiInput input;
    BiPlayer player;
    BiUiStats stats;
    u32 boot_ticks;
    u32 fps_window_start;
    unsigned int fps_frames = 0;
    int gfx_error;

    printf("\n%s %s - MILESTONE 2: %s\n", BI_TITLE, BI_VERSION, BI_MILESTONE_NAME);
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

    printf("gfx: %dx%d GS_PSM_32, z-buffer enabled, packet %d qwords\n",
           BI_SCREEN_WIDTH, BI_SCREEN_HEIGHT, BI_GFX_PACKET_QWORDS);

    bi_player_init(&player, 320.0f, 224.0f);

    stats.fps = 0.0f;
    stats.uptime_seconds = 0.0f;
    stats.frames = 0;
    stats.gfx_ok = 1;
    stats.dma_ok = 1;
    stats.player_x = player.x;
    stats.player_z = player.z;
    stats.stamina = player.stamina;
    stats.crouching = player.crouching;
    stats.on_ground = player.on_ground;

    boot_ticks = bi_time_ticks();
    fps_window_start = boot_ticks;

    while (1) {
        u32 now;

        bi_input_poll(&input);
        bi_player_update(&player, &input);

        stats.player_x = player.x;
        stats.player_z = player.z;
        stats.stamina = player.stamina;
        stats.crouching = player.crouching;
        stats.on_ground = player.on_ground;

        bi_gfx_frame_begin(&gfx, 8, 11, 16);
        bi_render_terrain(&gfx, &player);

        /* HUD is drawn without depth testing so it stays over the world. */
        gfx.q = draw_disable_tests(gfx.q, 0, &gfx.z);
        bi_gfx_rect(&gfx, 316, 222, 324, 224, 238, 238, 228);
        bi_gfx_rect(&gfx, 319, 218, 321, 228, 238, 238, 228);
        {
            char line[64];
            snprintf(line, sizeof(line), "POS %03d,%03d  STA %03d",
                     (int)player.x, (int)player.z, (int)player.stamina);
            bi_gfx_text(&gfx, 24, 428, 2, 190, 200, 220, line);
        }
        gfx.q = draw_enable_tests(gfx.q, 0, &gfx.z);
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
