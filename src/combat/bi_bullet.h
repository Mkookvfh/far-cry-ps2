/* Simple projectile system for FPS combat. */
#ifndef BI_BULLET_H
#define BI_BULLET_H

#define BI_MAX_BULLETS 48

typedef struct {
    float x, y, z;
    float vx, vy, vz;
    float life;
    int active;
} BiBullet;

typedef struct {
    BiBullet bullets[BI_MAX_BULLETS];
} BiBulletSystem;

void bi_bullet_init(BiBulletSystem *bs);
void bi_bullet_spawn(BiBulletSystem *bs, float x, float y, float z,
                     float dx, float dy, float dz, float speed);
void bi_bullet_update(BiBulletSystem *bs, float dt);
int bi_bullet_count_active(const BiBulletSystem *bs);

#endif /* BI_BULLET_H */