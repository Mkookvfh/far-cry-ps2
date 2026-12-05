/*
 * Graphics device.
 */
#include <gif_tags.h>
#include <gs_psm.h>
#include <dma.h>
#include <draw.h>
#include <graph.h>
#include <packet.h>

#include "bi_gfx.h"
#include "bi_font.h"

/*
 * Screen coordinates are 12.4 fixed point with a 2048x2048 origin offset on
 * the GS, so every vertex is emitted through this helper.
 */
#define BI_GS_X(x) (((x) << 4) + (2048 << 4))
#define BI_GS_Y(y) (((y) << 4) + (2048 << 4))

int bi_gfx_init(BiGfx *g)
{
    qword_t *q;
    int vram;

    g->ready = 0;
    g->packet = packet_init(BI_GFX_PACKET_QWORDS, PACKET_NORMAL);
    if (g->packet == NULL) {
        return -1;
    }

    dma_channel_initialize(DMA_CHANNEL_GIF, NULL, 0);
    dma_channel_fast_waits(DMA_CHANNEL_GIF);

    g->frame.width = BI_SCREEN_WIDTH;
    g->frame.height = BI_SCREEN_HEIGHT;
    g->frame.mask = 0;
    g->frame.psm = GS_PSM_32;
    vram = graph_vram_allocate(g->frame.width, g->frame.height,
                               g->frame.psm, GRAPH_ALIGN_PAGE);
    if (vram < 0) {
        return -2;
    }
    g->frame.address = (unsigned int)vram;

    /* Milestone 2: the z-buffer is live for the FPS world. */
    g->z.enable = DRAW_ENABLE;
    g->z.method = ZTEST_METHOD_GREATER_EQUAL;
    g->z.mask = 0;
    g->z.zsm = GS_ZBUF_32;
    vram = graph_vram_allocate(g->frame.width, g->frame.height,
                               GS_PSMZ_32, GRAPH_ALIGN_PAGE);
    if (vram < 0) {
        return -3;
    }
    g->z.address = (unsigned int)vram;

    if (graph_initialize(g->frame.address, g->frame.width, g->frame.height,
                         g->frame.psm, 0, 0) < 0) {
        return -4;
    }

    q = g->packet->data;
    q = draw_setup_environment(q, 0, &g->frame, &g->z);
    q = draw_disable_tests(q, 0, &g->z);
    q = draw_finish(q);
    dma_channel_send_normal(DMA_CHANNEL_GIF, g->packet->data,
                            (int)(q - g->packet->data), 0, 0);
    draw_wait_finish();

    g->ready = 1;
    return 0;
}

int bi_gfx_used_qwords(const BiGfx *g)
{
    if (g->packet == NULL || g->q == NULL) {
        return 0;
    }
    return (int)(g->q - g->packet->data);
}

static int gfx_room(const BiGfx *g, int need)
{
    return bi_gfx_used_qwords(g) + need + BI_GFX_HEADROOM < BI_GFX_PACKET_QWORDS;
}

void bi_gfx_frame_begin(BiGfx *g, unsigned char red, unsigned char green,
                        unsigned char blue)
{
    dma_wait_fast();
    g->q = g->packet->data;
    g->q = draw_clear(g->q, 0, 0.0f, 0.0f, (float)BI_SCREEN_WIDTH,
                      (float)BI_SCREEN_HEIGHT, red, green, blue);
    /* Clear the depth buffer every frame before 3D work. */
    g->z.method = ZTEST_METHOD_ALLPASS;
    g->q = draw_enable_tests(g->q, 0, &g->z);
    bi_gfx_rect(g, 0, 0, BI_SCREEN_WIDTH, BI_SCREEN_HEIGHT, red, green, blue);
    g->z.method = ZTEST_METHOD_GREATER_EQUAL;
    g->q = draw_enable_tests(g->q, 0, &g->z);
}

void bi_gfx_rect(BiGfx *g, int x0, int y0, int x1, int y1,
                 unsigned char red, unsigned char green, unsigned char blue)
{
    qword_t *q;

    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > BI_SCREEN_WIDTH) x1 = BI_SCREEN_WIDTH;
    if (y1 > BI_SCREEN_HEIGHT) y1 = BI_SCREEN_HEIGHT;
    if (x1 <= x0 || y1 <= y0) {
        return;
    }
    if (!gfx_room(g, BI_GFX_RECT_QWORDS)) {
        return;
    }

    q = g->q;
    PACK_GIFTAG(q, GIF_SET_TAG(4, 1, 0, 0, 0, 1), GIF_REG_AD);
    q++;
    PACK_GIFTAG(q, GIF_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), GIF_REG_PRIM);
    q++;
    PACK_GIFTAG(q, GIF_SET_RGBAQ(red, green, blue, 0x80, 0x3F800000), GIF_REG_RGBAQ);
    q++;
    PACK_GIFTAG(q, GIF_SET_XYZ(BI_GS_X(x0), BI_GS_Y(y0), 0), GIF_REG_XYZ2);
    q++;
    PACK_GIFTAG(q, GIF_SET_XYZ(BI_GS_X(x1), BI_GS_Y(y1), 0), GIF_REG_XYZ2);
    q++;
    g->q = q;
}

void bi_gfx_frame(BiGfx *g, int x0, int y0, int x1, int y1, int thickness,
                  unsigned char red, unsigned char green, unsigned char blue)
{
    if (thickness <= 0) {
        return;
    }
    bi_gfx_rect(g, x0, y0, x1, y0 + thickness, red, green, blue);
    bi_gfx_rect(g, x0, y1 - thickness, x1, y1, red, green, blue);
    bi_gfx_rect(g, x0, y0, x0 + thickness, y1, red, green, blue);
    bi_gfx_rect(g, x1 - thickness, y0, x1, y1, red, green, blue);
}

void bi_gfx_text(BiGfx *g, int x, int y, int scale,
                 unsigned char red, unsigned char green, unsigned char blue,
                 const char *text)
{
    int cursor_x = x;
    int cursor_y = y;
    const char *p;

    if (scale <= 0) {
        return;
    }

    for (p = text; *p != '\0'; p++) {
        const unsigned char *glyph;
        int row;

        if (*p == '\n') {
            cursor_x = x;
            cursor_y += (BI_FONT_GLYPH_H + 1) * scale;
            continue;
        }

        glyph = bi_font_glyph(*p);
        for (row = 0; row < BI_FONT_GLYPH_H; row++) {
            unsigned char bits = glyph[row];
            int col = 0;
            while (col < BI_FONT_GLYPH_W) {
                if (bits & (0x10 >> col)) {
                    int start = col;
                    while (col < BI_FONT_GLYPH_W && (bits & (0x10 >> col))) {
                        col++;
                    }
                    bi_gfx_rect(g, cursor_x + start * scale, cursor_y + row * scale,
                                cursor_x + col * scale, cursor_y + (row + 1) * scale,
                                red, green, blue);
                } else {
                    col++;
                }
            }
        }
        cursor_x += (BI_FONT_GLYPH_W + 1) * scale;
    }
}

void bi_gfx_text_right(BiGfx *g, int right_x, int y, int scale,
                       unsigned char red, unsigned char green, unsigned char blue,
                       const char *text)
{
    bi_gfx_text(g, right_x - bi_font_text_width(text, scale), y, scale,
                red, green, blue, text);
}

void bi_gfx_frame_end(BiGfx *g)
{
    g->q = draw_finish(g->q);
    dma_channel_send_normal(DMA_CHANNEL_GIF, g->packet->data,
                            (int)(g->q - g->packet->data), 0, 0);
    draw_wait_finish();
    graph_wait_vsync();
}

void bi_gfx_shutdown(BiGfx *g)
{
    draw_wait_finish();
    if (g->packet != NULL) {
        packet_free(g->packet);
        g->packet = NULL;
    }
    g->ready = 0;
}
