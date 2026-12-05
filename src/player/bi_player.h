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
    u16 previous_buttons;
    int crouching;
    int on_ground;
    int sprinting;
} BiPlayer;

void bi_player_init(BiPlayer *player, float x, float z);
void bi_player_update(BiPlayer *player, const BiInput *input,
                      float delta_seconds);

#endif /* BI_PLAYER_H */
