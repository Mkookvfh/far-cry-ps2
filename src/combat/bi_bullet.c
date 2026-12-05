#include <math.h>

#include "bi_bullet.h"
#include "bi_terrain.h"

#define BI_BULLET_LIFE 1.6f
#define BI_BULLET_GRAVITY 0.0f

void bi_bullet_init(BiBulletSystem *bs)
{
    int i;
    for (i = 0; i < BI_MAX_BULLETS; i++) {
        bs->bullets[i].active = 0;
    }
}

void bi_bullet_spawn(BiBulletSystem *bs, float x, float y, float z,
                     float dx, float dy, float dz, float speed)
{
    int i;
    for (i = 0; i < BI_MAX_BULLETS; i++) {
        if (!bs->bullets[i].active) {
            bs->bullets[i].x = x;
            bs->bullets[i].y = y;
            bs->bullets[i].z = z;
            bs->bullets[i].vx = dx * speed;
            bs->bullets[i].vy = dy * speed;
            bs->bullets[i].vz = dz * speed;
            bs->bullets[i].life = BI_BULLET_LIFE;
            bs->bullets[i].active = 1;
            return;
        }
    }
}

void bi_bullet_update(BiBulletSystem *bs, float dt)
{
    int i;
    for (i = 0; i < BI_MAX_BULLETS; i++) {
        BiBullet *b = &bs->bullets[i];
        if (!b->active) {
            continue;
        }
        b->x += b->vx * dt;
        b->y += b->vy * dt;
        b->z += b->vz * dt;
        b->vy -= BI_BULLET_GRAVITY * dt;
        b->life -= dt;
        if (b->life <= 0.0f) {
            b->active = 0;
        }
        /* Ground collision */
        if (b->y <= bi_terrain_height(b->x, b->z) + 0.5f) {
            b->active = 0;
        }
    }
}

int bi_bullet_count_active(const BiBulletSystem *bs)
{
    int i, n = 0;
    for (i = 0; i < BI_MAX_BULLETS; i++) {
        if (bs->bullets[i].active) {
            n++;
        }
    }
    return n;
}