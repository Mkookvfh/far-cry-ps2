/* Minimal perspective-projected terrain renderer for BLOOD ISLAND. */
#ifndef BI_RENDER_H
#define BI_RENDER_H

#include "bi_gfx.h"
#include "bi_player.h"

/* Draws the island terrain using the player camera and z-buffer. */
void bi_render_terrain(BiGfx *gfx, const BiPlayer *player);

/* Projects a world point to screen space. Returns 1 if in front of camera. */
int bi_render_project(const BiPlayer *player, float wx, float wy, float wz,
                      int *sx, int *sy, float *depth);

#endif /* BI_RENDER_H */