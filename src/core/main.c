/* BLOOD ISLAND - PlayStation 2 native entry point. */
#include <stdio.h>
#include <math.h>
#include <draw.h>

#include "blood_island.h"
#include "bi_boot.h"
#include "bi_gfx.h"
#include "bi_input.h"
#include "bi_time.h"
#include "bi_player.h"
#include "bi_render.h"
#include "bi_weapon.h"
#include "bi_bullet.h"
#include "bi_enemy.h"
#include "bi_npc.h"
#include "bi_scene.h"
#include "bi_terrain.h"
#include "bi_anim.h"

#define BI_PI 3.14159265358979323846f

static void spawn_default_enemies(BiEnemySystem *es)
{
    bi_enemy_spawn(es, 200.0f, 180.0f, 50.0f);
    bi_enemy_spawn(es, 420.0f, 160.0f, 50.0f);
    bi_enemy_spawn(es, 300.0f, 320.0f, 60.0f);
    bi_enemy_spawn(es, 150.0f, 300.0f, 40.0f);
    bi_enemy_spawn(es, 470.0f, 280.0f, 40.0f);
    bi_enemy_spawn(es, 320.0f, 120.0f, 70.0f);
}

static int handle_shooting(BiWeapon *weapon, BiBulletSystem *bs,
                           BiAnim *anim, const BiPlayer *player,
                           const BiInput *input)
{
    if (bi_weapon_try_fire(weapon, input)) {
        float yaw = player->camera.yaw * (BI_PI / 180.0f);
        float pitch = player->camera.pitch * (BI_PI / 180.0f);
        float cos_p = cosf(pitch);
        float fx = -sinf(yaw) * cos_p;
        float fy = sinf(pitch);
        float fz = cosf(yaw) * cos_p;
        bi_bullet_spawn(bs, player->x, player->y, player->z, fx, fy, fz, 90.0f);
        bi_anim_trigger_muzzle(anim);
        return 1;
    }
    return 0;
}

static void bullet_enemy_collisions(BiBulletSystem *bs, BiEnemySystem *es)
{
    int i, j;
    for (i = 0; i < BI_MAX_BULLETS; i++) {
        BiBullet *b = &bs->bullets[i];
        if (!b->active) {
            continue;
        }
        for (j = 0; j < BI_MAX_ENEMIES; j++) {
            BiEnemy *e = &es->enemies[j];
            if (!e->alive) {
                continue;
            }
            {
                float dx = b->x - e->x;
                float dy = b->y - e->y;
                float dz = b->z - e->z;
                if ((dx * dx + dy * dy + dz * dz) < 64.0f) {
                    bi_enemy_damage(es, j, 25.0f);
                    b->active = 0;
                    break;
                }
            }
        }
    }
}

static void handle_pickups(BiScene *scene, BiPlayer *player, BiWeapon *weapon)
{
    int i;
    for (i = 0; i < scene->count; i++) {
        BiSceneObject *o = &scene->objects[i];
        float dx, dz;
        if (!o->active) {
            continue;
        }
        if (o->type != BI_SCENE_HEALTH && o->type != BI_SCENE_AMMO) {
            continue;
        }
        dx = player->x - o->x;
        dz = player->z - o->z;
        if ((dx * dx + dz * dz) > 36.0f) {
            continue;
        }
        if (o->type == BI_SCENE_HEALTH) {
            player->health += 35.0f;
            if (player->health > 100.0f) {
                player->health = 100.0f;
            }
        } else {
            weapon->ammo += 8;
            if (weapon->ammo > weapon->max_ammo) {
                weapon->ammo = weapon->max_ammo;
            }
            weapon->reserve += 20;
        }
        o->active = 0;
    }
}

static void respawn_player(BiPlayer *player, BiWeapon *weapon)
{
    player->x = 320.0f;
    player->z = 224.0f;
    player->y = bi_terrain_height(player->x, player->z) + 10.0f;
    player->vel_y = 0.0f;
    player->health = 100.0f;
    player->on_ground = 1;
    weapon->ammo = weapon->max_ammo;
    weapon->reserve = 60;
    weapon->reloading = 0;
    weapon->cooldown = 0.0f;
}

static void enemy_damage_player(BiPlayer *player, BiEnemySystem *es)
{
    int i;
    for (i = 0; i < BI_MAX_ENEMIES; i++) {
        BiEnemy *e = &es->enemies[i];
        if (!e->alive) {
            continue;
        }
        {
            float dx = player->x - e->x;
            float dz = player->z - e->z;
            if ((dx * dx + dz * dz) < (e->attack_radius * e->attack_radius) &&
                player->health > 0.0f) {
                player->health -= 0.15f;
                if (player->health < 0.0f) {
                    player->health = 0.0f;
                }
            }
        }
    }
}

int main(void)
{
    static BiGfx gfx;
    BiInput input;
    BiPlayer player;
    BiWeapon weapon;
    BiBulletSystem bullets;
    BiEnemySystem enemies;
    BiNpcSystem npcs;
    BiScene scene;
    BiAnim anim;
    u32 prev_frame_ticks;
    u32 fps_window_start;
    unsigned int fps_frames = 0;
    int gfx_error;

    printf("\n%s %s - MILESTONE 8: %s\n", BI_TITLE, BI_VERSION, BI_MILESTONE_NAME);

    if (bi_boot_init() != 0) {
        printf("boot: continuing with degraded pad support\n");
    }

    bi_input_init();
    bi_time_init();

    gfx_error = bi_gfx_init(&gfx);
    if (gfx_error != 0) {
        printf("gfx: initialisation failed (%d)\n", gfx_error);
        return 1;
    }

    bi_player_init(&player, 320.0f, 224.0f);
    bi_weapon_init(&weapon, BI_WEAPON_PISTOL);
    bi_bullet_init(&bullets);
    bi_enemy_init(&enemies);
    spawn_default_enemies(&enemies);
    bi_npc_init(&npcs);
    bi_npc_spawn(&npcs, 260.0f, 200.0f, "Villager");
    bi_npc_spawn(&npcs, 380.0f, 260.0f, "Guard");
    bi_scene_init(&scene);
    bi_scene_load_island(&scene);
    bi_anim_init(&anim);

    prev_frame_ticks = bi_time_ticks();
    fps_window_start = prev_frame_ticks;

    while (1) {
        u32 now;
        float frame_dt;
        int i;
        char line[96];

        now = bi_time_ticks();
        frame_dt = bi_time_seconds(prev_frame_ticks, now);
        if (frame_dt <= 0.0f || frame_dt > 0.1f) {
            frame_dt = (1.0f / 60.0f);
        }
        prev_frame_ticks = now;

        bi_input_poll(&input);
        bi_player_update(&player, &input);
        bi_weapon_update(&weapon, frame_dt, &input);
        bi_weapon_handle_input(&weapon, &input);
        {
            int moving = (input.move_x != 0.0f || input.move_y != 0.0f);
            int fired = handle_shooting(&weapon, &bullets, &anim, &player, &input);
            bi_anim_update(&anim, frame_dt, moving, fired);
        }
        bi_bullet_update(&bullets, frame_dt);
        bullet_enemy_collisions(&bullets, &enemies);
        bi_enemy_update(&enemies, frame_dt, player.x, player.y, player.z);
        bi_npc_update(&npcs, frame_dt, player.x, player.z);
        bi_scene_update(&scene, player.x, player.z);
        enemy_damage_player(&player, &enemies);
        handle_pickups(&scene, &player, &weapon);
        if (player.health <= 0.0f) {
            respawn_player(&player, &weapon);
        }

        bi_gfx_frame_begin(&gfx, 8, 11, 16);
        bi_render_terrain(&gfx, &player);

        /* draw scene objects */
        for (i = 0; i < scene.count; i++) {
            BiSceneObject *o = &scene.objects[i];
            int sx, sy;
            unsigned char r = 90, g = 130, b = 70;
            if (!o->active) {
                continue;
            }
            if (o->type == BI_SCENE_BUILDING) { r = 150; g = 120; b = 90; }
            else if (o->type == BI_SCENE_ROCK) { r = 120; g = 115; b = 110; }
            else if (o->type == BI_SCENE_VILLAGE) { r = 200; g = 170; b = 90; }
            else if (o->type == BI_SCENE_HEALTH) { r = 60; g = 200; b = 120; }
            else if (o->type == BI_SCENE_AMMO) { r = 220; g = 200; b = 60; }
            if (bi_render_project(&player, o->x, o->y + o->h * 0.5f, o->z, &sx, &sy, NULL)) {
                int half = (int)(o->w * 0.5f);
                if (half < 2) half = 2;
                bi_gfx_rect(&gfx, sx - half, sy - (int)o->h, sx + half, sy, r, g, b);
            }
        }

        /* draw enemies */
        for (i = 0; i < BI_MAX_ENEMIES; i++) {
            BiEnemy *e = &enemies.enemies[i];
            int sx, sy;
            if (!e->alive) {
                continue;
            }
            if (bi_render_project(&player, e->x, e->y, e->z, &sx, &sy, NULL)) {
                unsigned char r = (e->state == BI_ENEMY_STATE_CHASE) ? 220 : 180;
                bi_gfx_rect(&gfx, sx - 4, sy - 12, sx + 4, sy, r, 40, 40);
            }
        }
        /* draw npcs */
        for (i = 0; i < BI_MAX_NPCS; i++) {
            BiNpc *n = &npcs.npcs[i];
            int sx, sy;
            if (!n->alive) {
                continue;
            }
            if (bi_render_project(&player, n->x, n->y, n->z, &sx, &sy, NULL)) {
                bi_gfx_rect(&gfx, sx - 3, sy - 10, sx + 3, sy, 60, 120, 220);
            }
        }
        /* draw bullets */
        for (i = 0; i < BI_MAX_BULLETS; i++) {
            BiBullet *b = &bullets.bullets[i];
            int sx, sy;
            if (!b->active) {
                continue;
            }
            if (bi_render_project(&player, b->x, b->y, b->z, &sx, &sy, NULL)) {
                bi_gfx_rect(&gfx, sx - 1, sy - 1, sx + 1, sy + 1, 255, 220, 80);
            }
        }

        /* HUD without depth */
        gfx.q = draw_disable_tests(gfx.q, 0, &gfx.z);
        if (bi_anim_muzzle_active(&anim)) {
            bi_gfx_rect(&gfx, 316, 222, 324, 224, 255, 240, 120);
            bi_gfx_rect(&gfx, 319, 218, 321, 228, 255, 240, 120);
        } else {
            bi_gfx_rect(&gfx, 316, 222, 324, 224, 238, 238, 228);
            bi_gfx_rect(&gfx, 319, 218, 321, 228, 238, 238, 228);
        }
        snprintf(line, sizeof(line), "HP %03d  AMMO %02d/%02d  ENEMIES %d",
                 (int)player.health, weapon.ammo, weapon.reserve,
                 bi_enemy_count_alive(&enemies));
        bi_gfx_text(&gfx, 24, 408, 2, 220, 180, 180, line);
        snprintf(line, sizeof(line), "POS %03d,%03d  STA %03d  BULLETS %d",
                 (int)player.x, (int)player.z, (int)player.stamina,
                 bi_bullet_count_active(&bullets));
        bi_gfx_text(&gfx, 24, 428, 2, 190, 200, 220, line);
        gfx.q = draw_enable_tests(gfx.q, 0, &gfx.z);
        bi_gfx_frame_end(&gfx);

        fps_frames++;



        if (fps_frames >= 30) {
            float elapsed = bi_time_seconds(fps_window_start, now);
            if (elapsed > 0.0001f) {
                /* fps available here if needed for HUD */
                (void)elapsed;
            }
            fps_window_start = now;
            fps_frames = 0;
        }
    }

    bi_gfx_shutdown(&gfx);
    return 0;
}