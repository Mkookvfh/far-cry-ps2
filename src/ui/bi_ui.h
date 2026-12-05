/*
 * HUD / menu drawing. Milestone 1 owns the foundation screen only.
 */
#ifndef BI_UI_H
#define BI_UI_H

#include "bi_boot.h"
#include "bi_gfx.h"
#include "bi_input.h"

typedef struct {
    float fps;
    float uptime_seconds;
    unsigned int frames;
    int gfx_ok;
    int dma_ok;
    float player_x;
    float player_z;
    float stamina;
    int crouching;
    int on_ground;
} BiUiStats;

/* Draws the BLOOD ISLAND foundation / system check screen. */
void bi_ui_draw_foundation(BiGfx *gfx, const BiInput *input,
                           const BiBootStatus *boot, const BiUiStats *stats);

#endif /* BI_UI_H */
