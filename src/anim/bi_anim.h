/* Lightweight animation state for weapon bob and muzzle flash. */
#ifndef BI_ANIM_H
#define BI_ANIM_H

typedef struct {
    float time;
    float bob_x;
    float bob_y;
    float muzzle_timer;
    int firing;
} BiAnim;

void bi_anim_init(BiAnim *anim);
void bi_anim_update(BiAnim *anim, float dt, int moving, int firing);
void bi_anim_trigger_muzzle(BiAnim *anim);
int bi_anim_muzzle_active(const BiAnim *anim);

#endif /* BI_ANIM_H */