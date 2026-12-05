#include <math.h>

#include "bi_enemy.h"
#include "bi_terrain.h"

#define BI_ENEMY_DEFAULT_HP 50.0f
#define BI_ENEMY_DEFAULT_DETECT 120.0f
#define BI_ENEMY_DEFAULT_ATTACK 18.0f
#define BI_ENEMY_DEFAULT_SPEED 1.1f
#define BI_ENEMY_PATROL_SPEED 0.6f

void bi_enemy_init(BiEnemySystem *es)
{
    int i;
    es->count = 0;
    for (i = 0; i < BI_MAX_ENEMIES; i++) {
        es->enemies[i].alive = 0;
    }
}

void bi_enemy_spawn(BiEnemySystem *es, float x, float z, float hp)
{
    int i;
    if (es->count >= BI_MAX_ENEMIES) {
        return;
    }
    /* find free slot */
    for (i = 0; i < BI_MAX_ENEMIES; i++) {
        if (!es->enemies[i].alive) {
            BiEnemy *e = &es->enemies[i];
            e->x = x;
            e->y = bi_terrain_height(x, z) + 6.0f;
            e->z = z;
            e->hp = (hp > 0.0f) ? hp : BI_ENEMY_DEFAULT_HP;
            e->max_hp = e->hp;
            e->alive = 1;
            e->state = BI_ENEMY_STATE_IDLE;
            e->detect_radius = BI_ENEMY_DEFAULT_DETECT;
            e->attack_radius = BI_ENEMY_DEFAULT_ATTACK;
            e->speed = BI_ENEMY_DEFAULT_SPEED;
            e->anchor_x = x;
            e->anchor_z = z;
            e->patrol_radius = 40.0f;
            e->patrol_angle = (float)i * 1.3f;
            es->count++;
            return;
        }
    }
}

void bi_enemy_update(BiEnemySystem *es, float dt, float player_x, float player_y,
                    float player_z)
{
    int i;
    for (i = 0; i < BI_MAX_ENEMIES; i++) {
        BiEnemy *e = &es->enemies[i];
        float dx, dz, dist;
        if (!e->alive) {
            continue;
        }
        dx = player_x - e->x;
        dz = player_z - e->z;
        dist = sqrtf(dx * dx + dz * dz);

        /* state transitions */
        if (e->state != BI_ENEMY_STATE_DEAD) {
            if (dist <= e->detect_radius) {
                e->state = BI_ENEMY_STATE_CHASE;
            } else if (e->state == BI_ENEMY_STATE_CHASE) {
                e->state = BI_ENEMY_STATE_IDLE;
            }
        }
        if (e->hp <= 0.0f) {
            e->alive = 0;
            e->state = BI_ENEMY_STATE_DEAD;
            continue;
        }

        /* movement */
        if (e->state == BI_ENEMY_STATE_CHASE) {
            if (dist > e->attack_radius) {
                float nx = dx / (dist > 0.001f ? dist : 1.0f);
                float nz = dz / (dist > 0.001f ? dist : 1.0f);
                e->x += nx * e->speed;
                e->z += nz * e->speed;
            }
        } else {
            /* patrol around anchor */
            e->patrol_angle += BI_ENEMY_PATROL_SPEED * dt;
            e->x = e->anchor_x + cosf(e->patrol_angle) * e->patrol_radius * 0.5f;
            e->z = e->anchor_z + sinf(e->patrol_angle) * e->patrol_radius * 0.5f;
        }
        e->y = bi_terrain_height(e->x, e->z) + 6.0f;
        (void)player_y;
    }
}

int bi_enemy_damage(BiEnemySystem *es, int index, float amount)
{
    if (index < 0 || index >= BI_MAX_ENEMIES) {
        return 0;
    }
    if (!es->enemies[index].alive) {
        return 0;
    }
    es->enemies[index].hp -= amount;
    if (es->enemies[index].hp <= 0.0f) {
        es->enemies[index].hp = 0.0f;
        es->enemies[index].alive = 0;
        es->enemies[index].state = BI_ENEMY_STATE_DEAD;
        if (es->count > 0) {
            es->count--;
        }
        return 1;
    }
    return 0;
}

int bi_enemy_count_alive(const BiEnemySystem *es)
{
    int i, n = 0;
    for (i = 0; i < BI_MAX_ENEMIES; i++) {
        if (es->enemies[i].alive) {
            n++;
        }
    }
    return n;
}