#include "bi_weapon.h"
#include <libpad.h>

#define BI_WEAPON_PISTOL_FIRE_RATE 0.35f
#define BI_WEAPON_PISTOL_MAG 12
#define BI_WEAPON_PISTOL_RESERVE 60
#define BI_WEAPON_RIFLE_FIRE_RATE 0.12f
#define BI_WEAPON_RIFLE_MAG 30
#define BI_WEAPON_RIFLE_RESERVE 120
#define BI_WEAPON_RELOAD_TIME 1.2f

void bi_weapon_init(BiWeapon *weapon, BiWeaponType type)
{
    weapon->type = type;
    weapon->reloading = 0;
    weapon->reload_timer = 0.0f;
    weapon->cooldown = 0.0f;
    weapon->r2_prev = 0;
    weapon->square_prev = 0;
    if (type == BI_WEAPON_RIFLE) {
        weapon->max_ammo = BI_WEAPON_RIFLE_MAG;
        weapon->ammo = BI_WEAPON_RIFLE_MAG;
        weapon->reserve = BI_WEAPON_RIFLE_RESERVE;
        weapon->fire_rate = BI_WEAPON_RIFLE_FIRE_RATE;
    } else {
        weapon->max_ammo = BI_WEAPON_PISTOL_MAG;
        weapon->ammo = BI_WEAPON_PISTOL_MAG;
        weapon->reserve = BI_WEAPON_PISTOL_RESERVE;
        weapon->fire_rate = BI_WEAPON_PISTOL_FIRE_RATE;
    }
}

void bi_weapon_update(BiWeapon *weapon, float dt, const BiInput *input)
{
    (void)input;
    if (weapon->cooldown > 0.0f) {
        weapon->cooldown -= dt;
        if (weapon->cooldown < 0.0f) {
            weapon->cooldown = 0.0f;
        }
    }
    if (weapon->reloading) {
        weapon->reload_timer -= dt;
        if (weapon->reload_timer <= 0.0f) {
            int need = weapon->max_ammo - weapon->ammo;
            if (need > weapon->reserve) {
                need = weapon->reserve;
            }
            weapon->ammo += need;
            weapon->reserve -= need;
            weapon->reloading = 0;
            weapon->reload_timer = 0.0f;
        }
    }
}

void bi_weapon_handle_input(BiWeapon *weapon, const BiInput *input)
{
    int square = (input->pressed & PAD_SQUARE) != 0;
    int edge = square && !weapon->square_prev;
    weapon->square_prev = square;
    if (edge) {
        bi_weapon_reload(weapon);
    }
}

int bi_weapon_try_fire(BiWeapon *weapon, const BiInput *input)
{
    int trigger = (input->pressed & PAD_R2) != 0;
    int edge = trigger && !weapon->r2_prev;
    weapon->r2_prev = trigger;
    if (!edge) {
        return 0;
    }
    if (weapon->reloading) {
        return 0;
    }
    if (weapon->cooldown > 0.0f) {
        return 0;
    }
    if (weapon->ammo <= 0) {
        bi_weapon_reload(weapon);
        return 0;
    }
    weapon->ammo--;
    weapon->cooldown = weapon->fire_rate;
    return 1;
}

void bi_weapon_reload(BiWeapon *weapon)
{
    if (weapon->reloading || weapon->reserve <= 0 || weapon->ammo >= weapon->max_ammo) {
        return;
    }
    weapon->reloading = 1;
    weapon->reload_timer = BI_WEAPON_RELOAD_TIME;
}