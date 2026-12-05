#include <math.h>

#include "bi_anim.h"

#define BI_ANIM_MUZZLE_TIME 0.08f

void bi_anim_init(BiAnim *anim)
{
    anim->time = 0.0f;
    anim->bob_x = 0.0f;
    anim->bob_y = 0.0f;
    anim->muzzle_timer = 0.0f;
    anim->firing = 0;
}

void bi_anim_update(BiAnim *anim, float dt, int moving, int firing)
{
    anim->time += dt;
    if (moving) {
        anim->bob_x = sinf(anim->time * 8.0f) * 2.0f;
        anim->bob_y = fabsf(sinf(anim->time * 8.0f)) * 1.5f;
    } else {
        anim->bob_x *= 0.9f;
        anim->bob_y *= 0.9f;
    }
    anim->firing = firing;
    if (anim->muzzle_timer > 0.0f) {
        anim->muzzle_timer -= dt;
        if (anim->muzzle_timer < 0.0f) {
            anim->muzzle_timer = 0.0f;
        }
    }
}

void bi_anim_trigger_muzzle(BiAnim *anim)
{
    anim->muzzle_timer = BI_ANIM_MUZZLE_TIME;
}

int bi_anim_muzzle_active(const BiAnim *anim)
{
    return anim->muzzle_timer > 0.0f;
}