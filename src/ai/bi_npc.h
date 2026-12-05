/* Friendly NPC for open world interactions. */
#ifndef BI_NPC_H
#define BI_NPC_H

#define BI_MAX_NPCS 16

typedef struct {
    float x, y, z;
    float anchor_x, anchor_z;
    float wander_radius;
    float angle;
    int alive;
    int talking;
    char name[16];
} BiNpc;

typedef struct {
    BiNpc npcs[BI_MAX_NPCS];
    int count;
} BiNpcSystem;

void bi_npc_init(BiNpcSystem *ns);
void bi_npc_spawn(BiNpcSystem *ns, float x, float z, const char *name);
void bi_npc_update(BiNpcSystem *ns, float dt, float player_x, float player_z);
int bi_npc_nearby(const BiNpcSystem *ns, float player_x, float player_z, float radius);

#endif /* BI_NPC_H */