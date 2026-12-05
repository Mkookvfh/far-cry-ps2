#include <math.h>
#include <string.h>

#include "bi_npc.h"
#include "bi_terrain.h"

void bi_npc_init(BiNpcSystem *ns)
{
    int i;
    ns->count = 0;
    for (i = 0; i < BI_MAX_NPCS; i++) {
        ns->npcs[i].alive = 0;
    }
}

void bi_npc_spawn(BiNpcSystem *ns, float x, float z, const char *name)
{
    int i;
    if (ns->count >= BI_MAX_NPCS) {
        return;
    }
    for (i = 0; i < BI_MAX_NPCS; i++) {
        if (!ns->npcs[i].alive) {
            BiNpc *n = &ns->npcs[i];
            n->x = x;
            n->y = bi_terrain_height(x, z) + 5.0f;
            n->z = z;
            n->anchor_x = x;
            n->anchor_z = z;
            n->wander_radius = 25.0f;
            n->angle = (float)i * 0.9f;
            n->alive = 1;
            n->talking = 0;
            if (name) {
                strncpy(n->name, name, sizeof(n->name) - 1);
                n->name[sizeof(n->name) - 1] = '\0';
            } else {
                n->name[0] = '\0';
            }
            ns->count++;
            return;
        }
    }
}

void bi_npc_update(BiNpcSystem *ns, float dt, float player_x, float player_z)
{
    int i;
    for (i = 0; i < BI_MAX_NPCS; i++) {
        BiNpc *n = &ns->npcs[i];
        float dx, dz, dist;
        if (!n->alive) {
            continue;
        }
        dx = player_x - n->x;
        dz = player_z - n->z;
        dist = sqrtf(dx * dx + dz * dz);
        n->talking = (dist < 14.0f);
        /* wander slowly */
        n->angle += 0.4f * dt;
        n->x = n->anchor_x + cosf(n->angle) * n->wander_radius * 0.4f;
        n->z = n->anchor_z + sinf(n->angle) * n->wander_radius * 0.4f;
        n->y = bi_terrain_height(n->x, n->z) + 5.0f;
    }
}

int bi_npc_nearby(const BiNpcSystem *ns, float player_x, float player_z, float radius)
{
    int i;
    for (i = 0; i < BI_MAX_NPCS; i++) {
        const BiNpc *n = &ns->npcs[i];
        float dx, dz;
        if (!n->alive) {
            continue;
        }
        dx = player_x - n->x;
        dz = player_z - n->z;
        if (sqrtf(dx * dx + dz * dz) <= radius) {
            return 1;
        }
    }
    return 0;
}