/* Enemy entities: placement, health and simple state. */
#ifndef BI_ENEMY_H
#define BI_ENEMY_H

#define BI_MAX_ENEMIES 24

typedef enum {
    BI_ENEMY_STATE_IDLE = 0,
    BI_ENEMY_STATE_ALERT,
    BI_ENEMY_STATE_CHASE,
    BI_ENEMY_STATE_SEARCH,
    BI_ENEMY_STATE_DEAD
} BiEnemyState;

typedef struct {
    float x, y, z;
    float hp;
    float max_hp;
    int alive;
    BiEnemyState state;
    float detect_radius;
    float attack_radius;
    float speed;
    /* patrol anchor */
    float anchor_x, anchor_z;
    float patrol_radius;
    float patrol_angle;
    /* AI detection */
    float last_player_x, last_player_z;
    float alert_timer;
    float search_timer;
    float hearing_radius;
} BiEnemy;

typedef struct {
    BiEnemy enemies[BI_MAX_ENEMIES];
    int count;
} BiEnemySystem;

void bi_enemy_init(BiEnemySystem *es);
void bi_enemy_spawn(BiEnemySystem *es, float x, float z, float hp);
void bi_enemy_update(BiEnemySystem *es, float dt, float player_x, float player_y,
                    float player_z);
int bi_enemy_damage(BiEnemySystem *es, int index, float amount);
int bi_enemy_count_alive(const BiEnemySystem *es);

#endif /* BI_ENEMY_H */