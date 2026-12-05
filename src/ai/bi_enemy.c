#include <math.h>

#include "bi_enemy.h"
#include "bi_terrain.h"

#define BI_ENEMY_DEFAULT_HP 50.0f
#define BI_ENEMY_DEFAULT_DETECT 110.0f
#define BI_ENEMY_DEFAULT_ATTACK 18.0f
#define BI_ENEMY_DEFAULT_SPEED 1.3f
#define BI_ENEMY_PATROL_SPEED 0.7f
#define BI_ENEMY_ALERT_TIME 0.6f
#define BI_ENEMY_SEARCH_TIME 2.5f
#define BI_ENEMY_HEARING 60.0f
#define BI_ENEMY_GROUP_RADIUS 160.0f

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
            e->last_player_x = x;
            e->last_player_z = z;
            e->alert_timer = 0.0f;
            e->search_timer = 0.0f;
            e->hearing_radius = BI_ENEMY_HEARING;
            es->count++;
            return;
        }
    }
}

/* Line of sight: distance-based, ignoring terrain occlusion (cheap). */
static int enemy_has_los(const BiEnemy *e, float px, float py, float pz)
{
    int k;
    for (k = 1; k < 5; k++) {
        float t = (float)k / 5.0f;
        float sx = e->x + (px - e->x) * t;
        float sz = e->z + (pz - e->z) * t;
        float sy = e->y + (py - e->y) * t;
        if (bi_terrain_height(sx, sz) > sy + 1.0f) {
            return 0;
        }
    }
    return 1;
}

static int enemy_can_see(const BiEnemy *e, float px, float py, float pz)
{
    float dx = px - e->x;
    float dz = pz - e->z;
    float r = e->detect_radius;
    if ((dx * dx + dz * dz) > (r * r)) {
        return 0;
    }
    return enemy_has_los(e, px, py, pz);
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

        /* hearing: noise from sprinting handled by caller? Use proximity */
        if ((dx * dx + dz * dz) <= (e->hearing_radius * e->hearing_radius) &&
            e->state == BI_ENEMY_STATE_IDLE) {
            e->state = BI_ENEMY_STATE_ALERT;
            e->alert_timer = BI_ENEMY_ALERT_TIME;
            e->last_player_x = player_x;
            e->last_player_z = player_z;
        }

        if (e->state == BI_ENEMY_STATE_IDLE) {
            if (enemy_can_see(e, player_x, player_y, player_z)) {
                e->state = BI_ENEMY_STATE_ALERT;
                e->alert_timer = BI_ENEMY_ALERT_TIME;
                e->last_player_x = player_x;
                e->last_player_z = player_z;
            }
        } else if (e->state == BI_ENEMY_STATE_ALERT) {
            e->alert_timer -= dt;
            e->last_player_x = player_x;
            e->last_player_z = player_z;
            if (e->alert_timer <= 0.0f) {
                e->state = BI_ENEMY_STATE_CHASE;
            }
            if (!enemy_can_see(e, player_x, player_y, player_z)) {
                e->state = BI_ENEMY_STATE_SEARCH;
                e->search_timer = BI_ENEMY_SEARCH_TIME;
            }
        } else if (e->state == BI_ENEMY_STATE_CHASE) {
            e->last_player_x = player_x;
            e->last_player_z = player_z;
            if (!enemy_can_see(e, player_x, player_y, player_z)) {
                e->state = BI_ENEMY_STATE_SEARCH;
                e->search_timer = BI_ENEMY_SEARCH_TIME;
            }
        } else if (e->state == BI_ENEMY_STATE_SEARCH) {
            e->search_timer -= dt;
            if (enemy_can_see(e, player_x, player_y, player_z)) {
                e->state = BI_ENEMY_STATE_ALERT;
                e->alert_timer = BI_ENEMY_ALERT_TIME;
            } else if (e->search_timer <= 0.0f) {
                e->state = BI_ENEMY_STATE_IDLE;
            }
        }

        if (e->hp <= 0.0f) {
            e->alive = 0;
            e->state = BI_ENEMY_STATE_DEAD;
            continue;
        }

        /* group alert: propagate detection to nearby idle enemies */
        if (e->state == BI_ENEMY_STATE_ALERT || e->state == BI_ENEMY_STATE_CHASE) {
            int j;
            for (j = 0; j < BI_MAX_ENEMIES; j++) {
                BiEnemy *other = &es->enemies[j];
                float gdx, gdz;
                if (j == i || !other->alive) {
                    continue;
                }
                if (other->state != BI_ENEMY_STATE_IDLE) {
                    continue;
                }
                gdx = e->x - other->x;
                gdz = e->z - other->z;
                if ((gdx * gdx + gdz * gdz) <=
                    (BI_ENEMY_GROUP_RADIUS * BI_ENEMY_GROUP_RADIUS)) {
                    other->state = BI_ENEMY_STATE_ALERT;
                    other->alert_timer = BI_ENEMY_ALERT_TIME;
                    other->last_player_x = player_x;
                    other->last_player_z = player_z;
                }
            }
        }

        /* movement */
        if (e->state == BI_ENEMY_STATE_CHASE) {
            if (dist > e->attack_radius) {
                float nx = dx / (dist > 0.001f ? dist : 1.0f);
                float nz = dz / (dist > 0.001f ? dist : 1.0f);
                e->x += nx * e->speed;
                e->z += nz * e->speed;
            }
        } else if (e->state == BI_ENEMY_STATE_SEARCH) {
            float sdx = e->last_player_x - e->x;
            float sdz = e->last_player_z - e->z;
            float sdist = sqrtf(sdx * sdx + sdz * sdz);
            if (sdist > 2.0f) {
                e->x += (sdx / sdist) * e->speed * 0.7f;
                e->z += (sdz / sdist) * e->speed * 0.7f;
            }
        } else {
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
    /* alert nearby? simple: damage makes chase */
    es->enemies[index].state = BI_ENEMY_STATE_CHASE;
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