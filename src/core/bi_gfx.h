/*
 * Graphics device: GS setup, one DMA packet per frame, flat primitives and
 * bitmap text. Milestone 1 renders a 2D foundation screen; the z-buffer is
 * already carved out of VRAM for the 3D work of Milestone 2.
 */
#ifndef BI_GFX_H
#define BI_GFX_H

#include <tamtypes.h>
#include <draw.h>
#include <packet.h>

#include "blood_island.h"

/* One qword per GIF tag word of a flat rectangle. */
#define BI_GFX_PACKET_QWORDS 32768
#define BI_GFX_RECT_QWORDS 6
#define BI_GFX_HEADROOM 64

typedef struct {
    packet_t *packet;
    qword_t *q;
    framebuffer_t frame;
    zbuffer_t z;
    int ready;
} BiGfx;

/* Sets up DMA, GS, framebuffer, depth buffer. Returns 0 on success. */
int bi_gfx_init(BiGfx *g);

/* Starts a frame and clears the screen to (red, green, blue). */
void bi_gfx_frame_begin(BiGfx *g, unsigned char red, unsigned char green,
                        unsigned char blue);

/* Filled, untextured rectangle; coordinates are clipped to the screen. */
void bi_gfx_rect(BiGfx *g, int x0, int y0, int x1, int y1,
                 unsigned char red, unsigned char green, unsigned char blue);

/* Rectangle outline of the given thickness. */
void bi_gfx_frame(BiGfx *g, int x0, int y0, int x1, int y1, int thickness,
                  unsigned char red, unsigned char green, unsigned char blue);

/* Bitmap text at an integer scale (1 = 5x7 pixels per glyph). */
void bi_gfx_text(BiGfx *g, int x, int y, int scale,
                 unsigned char red, unsigned char green, unsigned char blue,
                 const char *text);

/* Text right-aligned to the given x coordinate. */
void bi_gfx_text_right(BiGfx *g, int right_x, int y, int scale,
                       unsigned char red, unsigned char green, unsigned char blue,
                       const char *text);

/* Sends the packet, waits for the GS and one vblank. */
void bi_gfx_frame_end(BiGfx *g);

/* Releases the packet and VRAM. */
void bi_gfx_shutdown(BiGfx *g);

/* Qwords used by the frame that was just built (diagnostics). */
int bi_gfx_used_qwords(const BiGfx *g);

#endif /* BI_GFX_H */
