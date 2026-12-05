/* FPS weapon state: ammo, fire rate and trigger handling. */
#ifndef BI_WEAPON_H
#define BI_WEAPON_H

#include "bi_input.h"

typedef enum {
    BI_WEAPON_PISTOL = 0,
    BI_WEAPON_RIFLE,
    BI_WEAPON_COUNT
} BiWeaponType;

typedef struct {
    BiWeaponType type;
    int ammo;
    int max_ammo;
    int reserve;
    float cooldown;
    float fire_rate;
    int reloading;
    float reload_timer;
    int r2_prev;
    int square_prev;
} BiWeapon;

void bi_weapon_init(BiWeapon *weapon, BiWeaponType type);
void bi_weapon_update(BiWeapon *weapon, float dt, const BiInput *input);
/* Handles non-fire buttons such as reload. */
void bi_weapon_handle_input(BiWeapon *weapon, const BiInput *input);
/* Returns 1 when a shot was fired this frame. */
int bi_weapon_try_fire(BiWeapon *weapon, const BiInput *input);
void bi_weapon_reload(BiWeapon *weapon);

#endif /* BI_WEAPON_H */