#include <math.h>

#include "bi_scene.h"
#include "bi_terrain.h"

static void add_object(BiScene *scene, BiSceneObjectType type, float x, float z,
                       float w, float h)
{
    if (scene->count >= BI_MAX_SCENE_OBJECTS) {
        return;
    }
    scene->objects[scene->count].type = type;
    scene->objects[scene->count].x = x;
    scene->objects[scene->count].y = bi_terrain_height(x, z);
    scene->objects[scene->count].z = z;
    scene->objects[scene->count].w = w;
    scene->objects[scene->count].h = h;
    scene->objects[scene->count].active = 1;
    scene->count++;
}

void bi_scene_init(BiScene *scene)
{
    int i;
    scene->count = 0;
    scene->loaded_region = -1;
    for (i = 0; i < BI_MAX_SCENE_OBJECTS; i++) {
        scene->objects[i].active = 0;
    }
}

void bi_scene_load_island(BiScene *scene)
{
    int i;
    bi_scene_init(scene);
    /* forest ring */
    for (i = 0; i < 18; i++) {
        float a = (float)i * 0.349f;
        float r = 150.0f + (float)(i % 3) * 20.0f;
        float x = 320.0f + cosf(a) * r;
        float z = 224.0f + sinf(a) * r * 0.7f;
        add_object(scene, BI_SCENE_TREE, x, z, 4.0f, 10.0f);
    }
    /* village cluster */
    add_object(scene, BI_SCENE_BUILDING, 250.0f, 210.0f, 18.0f, 12.0f);
    add_object(scene, BI_SCENE_BUILDING, 275.0f, 205.0f, 14.0f, 10.0f);
    add_object(scene, BI_SCENE_BUILDING, 245.0f, 230.0f, 20.0f, 14.0f);
    add_object(scene, BI_SCENE_VILLAGE, 260.0f, 218.0f, 40.0f, 40.0f);
    /* rocks */
    add_object(scene, BI_SCENE_ROCK, 360.0f, 160.0f, 6.0f, 4.0f);
    add_object(scene, BI_SCENE_ROCK, 300.0f, 300.0f, 8.0f, 5.0f);
    add_object(scene, BI_SCENE_ROCK, 420.0f, 280.0f, 5.0f, 3.0f);
    /* extra trees */
    add_object(scene, BI_SCENE_TREE, 180.0f, 150.0f, 4.0f, 9.0f);
    add_object(scene, BI_SCENE_TREE, 460.0f, 340.0f, 4.0f, 9.0f);
    /* pickups */
    add_object(scene, BI_SCENE_HEALTH, 280.0f, 230.0f, 6.0f, 6.0f);
    add_object(scene, BI_SCENE_AMMO, 360.0f, 190.0f, 6.0f, 6.0f);
    add_object(scene, BI_SCENE_HEALTH, 420.0f, 300.0f, 6.0f, 6.0f);
    scene->loaded_region = 0;
}

void bi_scene_load_region(BiScene *scene, int region)
{
    /* For now only one island scene; region param reserved. */
    (void)region;
    bi_scene_load_island(scene);
}

void bi_scene_update(BiScene *scene, float player_x, float player_z)
{
    (void)scene;
    (void)player_x;
    (void)player_z;
    /* reserved for streaming regions */
}

int bi_scene_object_count(const BiScene *scene)
{
    return scene->count;
}