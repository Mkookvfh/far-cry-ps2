#ifndef BI_PLAYER_H
#define BI_PLAYER_H

#include "bi_camera.h"
#include "bi_input.h"

typedef struct {
    BiCamera camera;
    float x;
    float y;
    float z;
    float vel_y;
    float stamina;
    int crouching;
    int on_ground;
    int sprinting;
    float health;
    float max_health;
    int ammo_reserve;
} BiPlayer;

void bi_player_init(BiPlayer *player, float x, float z);
void bi_player_update(BiPlayer *player, const BiInput *input);

#endif /* BI_PLAYER_H */
