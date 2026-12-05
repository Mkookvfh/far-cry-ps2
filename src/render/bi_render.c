/*
 * Minimal 3D terrain renderer.
 *
 * This reuses the camera/player state built in Milestone 2 and projects the
 * same island height field used by the player.  It is intentionally simple:
 * a fixed terrain grid, flat-shaded triangles, painter-friendly z-buffer
 * values and no textures or models yet.
 */
#include <math.h>

#include <gif_tags.h>
#include <draw.h>

#include "bi_render.h"
#include "bi_terrain.h"

#define BI_RENDER_PI 3.14159265358979323846f
#define BI_RENDER_MAX_TRIANGLES 768
#define BI_RENDER_TRI_QWORDS 7

typedef struct {
    float x;
    float y;
    float z;
} BiRenderVec3;

typedef struct {
    BiRenderVec3 v[3];
    int sx[3];
    int sy[3];
    unsigned int sz[3];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    float depth;
} BiRenderTriangle;

static BiRenderTriangle render_triangles[BI_RENDER_MAX_TRIANGLES];
static int render_triangle_count;

static void render_add_triangle(BiRenderVec3 a, BiRenderVec3 b, BiRenderVec3 c,
                               unsigned char r, unsigned char g, unsigned char blue)
{
    BiRenderTriangle *t;

    if (render_triangle_count >= BI_RENDER_MAX_TRIANGLES) {
        return;
    }
    t = &render_triangles[render_triangle_count++];
    t->v[0] = a;
    t->v[1] = b;
    t->v[2] = c;
    t->r = r;
    t->g = g;
    t->b = blue;
}

static void render_add_quad(BiRenderVec3 a, BiRenderVec3 b, BiRenderVec3 c,
                            BiRenderVec3 d, unsigned char r, unsigned char g,
                            unsigned char blue)
{
    render_add_triangle(a, b, c, r, g, blue);
    render_add_triangle(a, c, d, r, g, blue);
}

static void build_terrain(void)
{
    int ix;
    int iz;
    const float x0 = 54.0f;
    const float z0 = 26.0f;
    const float step_x = 34.0f;
    const float step_z = 34.0f;

    render_triangle_count = 0;

    for (iz = 0; iz < 12; iz++) {
        for (ix = 0; ix < 16; ix++) {
            float x = x0 + (float)ix * step_x;
            float z = z0 + (float)iz * step_z;
            float cx = x + step_x * 0.5f;
            float cz = z + step_z * 0.5f;
            float nx = (cx - 320.0f) / 218.0f;
            float nz = (cz - 224.0f) / 164.0f;
            float d = nx * nx + nz * nz;
            BiRenderVec3 a;
            BiRenderVec3 b;
            BiRenderVec3 c;
            BiRenderVec3 e;
            float h;
            unsigned char r;
            unsigned char g;
            unsigned char blue;

            if (d > 1.28f) {
                continue;
            }

            a.x = x;
            a.y = bi_terrain_height(x, z);
            a.z = z;

            b.x = x + step_x;
            b.y = bi_terrain_height(x + step_x, z);
            b.z = z;

            c.x = x + step_x;
            c.y = bi_terrain_height(x + step_x, z + step_z);
            c.z = z + step_z;

            e.x = x;
            e.y = bi_terrain_height(x, z + step_z);
            e.z = z + step_z;

            h = (a.y + b.y + c.y + e.y) * 0.25f;
            if (h < 3.0f) {
                r = 190;
                g = 160;
                blue = 104;
            } else if (h < 14.0f) {
                r = 54;
                g = 142;
                blue = 68;
            } else {
                r = 38;
                g = 108;
                blue = 58;
            }
            if (d > 1.0f) {
                r = 170;
                g = 145;
                blue = 92;
            }

            render_add_quad(a, b, c, e, r, g, blue);
        }
    }
}

static void camera_transform(BiRenderVec3 v, float px, float py, float pz,
                            float yaw, float pitch, float *cx, float *cy,
                            float *cz)
{
    float dx = v.x - px;
    float dy = v.y - py;
    float dz = v.z - pz;
    float sy = sinf(yaw);
    float cyaw = cosf(yaw);
    float cp = cosf(pitch);
    float sp = sinf(pitch);
    float right = dx * cyaw + dz * sy;
    float forward = dx * sy - dz * cyaw;

    *cx = right;
    *cy = dy * cp - forward * sp;
    *cz = dy * sp + forward * cp;
}

static qword_t *draw_render_triangle(qword_t *q, const BiRenderTriangle *t)
{
    PACK_GIFTAG(q, GIF_SET_TAG(5, 1, 0, 0, 0, 1), GIF_REG_AD);
    q++;
    PACK_GIFTAG(q, GIF_SET_PRIM(3, 0, 0, 0, 0, 0, 0, 0, 0), GIF_REG_PRIM);
    q++;
    PACK_GIFTAG(q, GIF_SET_RGBAQ(t->r, t->g, t->b, 0x80, 0x3F800000),
                GIF_REG_RGBAQ);
    q++;
    PACK_GIFTAG(q, GIF_SET_XYZ((t->sx[0] << 4) + (2048 << 4),
                               (t->sy[0] << 4) + (2048 << 4), t->sz[0]),
                GIF_REG_XYZ2);
    q++;
    PACK_GIFTAG(q, GIF_SET_XYZ((t->sx[1] << 4) + (2048 << 4),
                               (t->sy[1] << 4) + (2048 << 4), t->sz[1]),
                GIF_REG_XYZ2);
    q++;
    PACK_GIFTAG(q, GIF_SET_XYZ((t->sx[2] << 4) + (2048 << 4),
                               (t->sy[2] << 4) + (2048 << 4), t->sz[2]),
                GIF_REG_XYZ2);
    q++;
    return q;
}

void bi_render_terrain(BiGfx *gfx, const BiPlayer *player)
{
    int i;
    int j;
    float yaw = player->camera.yaw * (BI_RENDER_PI / 180.0f);
    float pitch = player->camera.pitch * (BI_RENDER_PI / 180.0f);

    /* Simple sky/water backdrop before the height field. */
    bi_gfx_rect(gfx, 0, 0, BI_SCREEN_WIDTH, 210, 88, 184, 232);
    bi_gfx_rect(gfx, 0, 210, BI_SCREEN_WIDTH, 282, 28, 132, 186);

    build_terrain();

    for (i = 0; i < render_triangle_count; i++) {
        BiRenderTriangle *t = &render_triangles[i];
        int valid = 1;
        int on_screen = 0;
        float sum = 0.0f;

        for (j = 0; j < 3; j++) {
            float cx;
            float cy;
            float cz;
            float normalized_depth;

            camera_transform(t->v[j], player->x, player->y, player->z, yaw,
                             pitch, &cx, &cy, &cz);
            if (cz < 8.0f) {
                valid = 0;
                break;
            }

            t->sx[j] = (int)(320.0f + cx * 270.0f / cz);
            t->sy[j] = (int)(224.0f - cy * 270.0f / cz);

            if (t->sx[j] >= -32 && t->sx[j] <= BI_SCREEN_WIDTH + 32 &&
                t->sy[j] >= -32 && t->sy[j] <= BI_SCREEN_HEIGHT + 32) {
                on_screen = 1;
            }

            normalized_depth = cz / 600.0f;
            if (normalized_depth < 0.0f) {
                normalized_depth = 0.0f;
            }
            if (normalized_depth > 1.0f) {
                normalized_depth = 1.0f;
            }
            /* Reverse depth: closer vertices receive larger GS Z values. */
            t->sz[j] =
                (unsigned int)(16777215.0f - normalized_depth * 16777214.0f);

            if (t->sx[j] < 0) {
                t->sx[j] = 0;
            }
            if (t->sx[j] > BI_SCREEN_WIDTH - 1) {
                t->sx[j] = BI_SCREEN_WIDTH - 1;
            }
            if (t->sy[j] < 0) {
                t->sy[j] = 0;
            }
            if (t->sy[j] > BI_SCREEN_HEIGHT - 1) {
                t->sy[j] = BI_SCREEN_HEIGHT - 1;
            }

            sum += cz;
        }

        if (valid && !on_screen) {
            valid = 0;
        }
        if (valid) {
            t->depth = sum / 3.0f;
        } else {
            t->depth = -1.0f;
        }
    }

    /* Painter's ordering keeps the closest triangles from fighting the simple
       z-buffer while the hardware depth test still rejects hidden fragments. */
    for (i = 1; i < render_triangle_count; i++) {
        BiRenderTriangle key = render_triangles[i];
        int k = i - 1;

        while (k >= 0 && render_triangles[k].depth < key.depth) {
            render_triangles[k + 1] = render_triangles[k];
            k--;
        }
        render_triangles[k + 1] = key;
    }

    for (i = 0; i < render_triangle_count; i++) {
        if (render_triangles[i].depth <= 0.0f) {
            continue;
        }
        if (bi_gfx_used_qwords(gfx) + BI_RENDER_TRI_QWORDS + 64 >=
            BI_GFX_PACKET_QWORDS) {
            break;
        }
        gfx->q = draw_render_triangle(gfx->q, &render_triangles[i]);
    }
}

int bi_render_project(const BiPlayer *player, float wx, float wy, float wz,
                      int *sx, int *sy, float *depth)
{
    float yaw = player->camera.yaw * (BI_RENDER_PI / 180.0f);
    float pitch = player->camera.pitch * (BI_RENDER_PI / 180.0f);
    float cx, cy, cz;
    BiRenderVec3 v;
    v.x = wx; v.y = wy; v.z = wz;
    camera_transform(v, player->x, player->y, player->z, yaw, pitch, &cx, &cy, &cz);
    if (cz < 8.0f) {
        return 0;
    }
    *sx = (int)(320.0f + cx * 270.0f / cz);
    *sy = (int)(224.0f - cy * 270.0f / cz);
    if (depth) {
        *depth = cz;
    }
    return 1;
}