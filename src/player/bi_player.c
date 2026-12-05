#include <math.h>
#include <libpad.h>

#include "bi_player.h"
#include "bi_terrain.h"

#define ISLAND_MIN_X 112.0f
#define ISLAND_MAX_X 528.0f
#define ISLAND_MIN_Z 72.0f
#define ISLAND_MAX_Z 376.0f

/* Speeds are units per second, tuned to preserve the old 60 Hz feel. */
#define BI_PLAYER_WALK_SPEED 120.0f
#define BI_PLAYER_RUN_SPEED 192.0f
#define BI_PLAYER_CROUCH_SPEED 72.0f
#define BI_PLAYER_STAND_HEIGHT 10.0f
#define BI_PLAYER_CROUCH_HEIGHT 6.0f
#define BI_PLAYER_JUMP_SPEED 360.0f
#define BI_PLAYER_GRAVITY 1260.0f
#define BI_PLAYER_STAMINA_MAX 100.0f
#define BI_PLAYER_STAMINA_DRAIN 33.0f
#define BI_PLAYER_STAMINA_REGEN 14.4f
#define BI_PLAYER_MAX_DELTA 0.05f
#define PI_F 3.14159265358979323846f

void bi_player_init(BiPlayer *player, float x, float z)
{
    player->x = x;
    player->y = bi_terrain_height(x, z) + BI_PLAYER_STAND_HEIGHT;
    player->z = z;
    player->vel_y = 0.0f;
    player->stamina = BI_PLAYER_STAMINA_MAX;
    player->previous_buttons = 0;
    player->crouching = 0;
    player->on_ground = 1;
    player->sprinting = 0;
    bi_camera_init(&player->camera, 0.0f, 0.0f);
}

void bi_player_update(BiPlayer *player, const BiInput *input,
                      float delta_seconds)
{
    float move_x;
    float move_y;
    float yaw_radians;
    float world_dx;
    float world_dz;
    float speed;
    int moving;
    int jump_pressed;
    float eye_height;
    float ground_y;

    if (delta_seconds < 0.0f) {
        delta_seconds = 0.0f;
    } else if (delta_seconds > BI_PLAYER_MAX_DELTA) {
        delta_seconds = BI_PLAYER_MAX_DELTA;
    }

    bi_camera_update(&player->camera, input, delta_seconds);
    player->crouching = (input->pressed & PAD_L1) != 0;

    move_x = input->move_x;
    move_y = input->move_y;
    if (move_x != 0.0f && move_y != 0.0f) {
        move_x *= 0.7071f;
        move_y *= 0.7071f;
    }

    yaw_radians = player->camera.yaw * (PI_F / 180.0f);
    world_dx = move_x * cosf(yaw_radians) - move_y * sinf(yaw_radians);
    world_dz = move_x * sinf(yaw_radians) + move_y * cosf(yaw_radians);
    moving = (move_x != 0.0f || move_y != 0.0f);

    player->sprinting = ((input->pressed & PAD_R1) != 0) && moving &&
                        player->stamina > 0.0f && !player->crouching;

    if (player->sprinting) {
        speed = BI_PLAYER_RUN_SPEED;
    } else if (player->crouching) {
        speed = BI_PLAYER_CROUCH_SPEED;
    } else {
        speed = BI_PLAYER_WALK_SPEED;
    }

    if (player->sprinting) {
        player->stamina -= BI_PLAYER_STAMINA_DRAIN * delta_seconds;
        if (player->stamina < 0.0f) {
            player->stamina = 0.0f;
        }
    } else {
        player->stamina += BI_PLAYER_STAMINA_REGEN * delta_seconds;
        if (player->stamina > BI_PLAYER_STAMINA_MAX) {
            player->stamina = BI_PLAYER_STAMINA_MAX;
        }
    }

    jump_pressed = (input->pressed & PAD_CROSS) != 0 &&
                   (player->previous_buttons & PAD_CROSS) == 0;
    player->previous_buttons = input->pressed;
    if (player->on_ground && jump_pressed) {
        player->vel_y = BI_PLAYER_JUMP_SPEED;
        player->on_ground = 0;
    }

    player->x += world_dx * speed * delta_seconds;
    player->z += world_dz * speed * delta_seconds;

    if (player->x < ISLAND_MIN_X) player->x = ISLAND_MIN_X;
    if (player->x > ISLAND_MAX_X) player->x = ISLAND_MAX_X;
    if (player->z < ISLAND_MIN_Z) player->z = ISLAND_MIN_Z;
    if (player->z > ISLAND_MAX_Z) player->z = ISLAND_MAX_Z;

    if (!player->on_ground) {
        player->y += player->vel_y * delta_seconds;
        player->vel_y -= BI_PLAYER_GRAVITY * delta_seconds;
    }

    eye_height = player->crouching ? BI_PLAYER_CROUCH_HEIGHT : BI_PLAYER_STAND_HEIGHT;
    ground_y = bi_terrain_height(player->x, player->z) + eye_height;

    if (player->y <= ground_y) {
        player->y = ground_y;
        player->vel_y = 0.0f;
        player->on_ground = 1;
    }
}
