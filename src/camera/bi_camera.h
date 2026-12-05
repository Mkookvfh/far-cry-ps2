#ifndef BI_CAMERA_H
#define BI_CAMERA_H

#include "bi_input.h"

typedef struct {
    float yaw;
    float pitch;
} BiCamera;

void bi_camera_init(BiCamera *camera, float yaw, float pitch);
void bi_camera_update(BiCamera *camera, const BiInput *input,
                      float delta_seconds);

#endif /* BI_CAMERA_H */
