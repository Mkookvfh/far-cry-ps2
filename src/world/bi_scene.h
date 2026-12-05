/* Open-world scene: objects (trees, buildings, rocks) and loading. */
#ifndef BI_SCENE_H
#define BI_SCENE_H

#define BI_MAX_SCENE_OBJECTS 128

typedef enum {
    BI_SCENE_TREE = 0,
    BI_SCENE_BUILDING,
    BI_SCENE_ROCK,
    BI_SCENE_VILLAGE,
    BI_SCENE_HEALTH,
    BI_SCENE_AMMO,
    BI_SCENE_OBJECT_COUNT
} BiSceneObjectType;

typedef struct {
    BiSceneObjectType type;
    float x, y, z;
    float w, h;
    int active;
} BiSceneObject;

typedef struct {
    BiSceneObject objects[BI_MAX_SCENE_OBJECTS];
    int count;
    int loaded_region;
} BiScene;

void bi_scene_init(BiScene *scene);
void bi_scene_load_island(BiScene *scene);
void bi_scene_load_region(BiScene *scene, int region);
void bi_scene_update(BiScene *scene, float player_x, float player_z);
int bi_scene_object_count(const BiScene *scene);

#endif /* BI_SCENE_H */