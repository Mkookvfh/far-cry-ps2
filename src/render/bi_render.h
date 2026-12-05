/* Minimal perspective-projected terrain renderer for BLOOD ISLAND. */
#ifndef BI_RENDER_H
#define BI_RENDER_H

#include "bi_gfx.h"
#include "bi_player.h"

/* Draws the island terrain using the player camera and z-buffer. */
void bi_render_terrain(BiGfx *gfx, const BiPlayer *player);

#endif /* BI_RENDER_H */