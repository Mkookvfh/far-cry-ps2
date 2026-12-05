#include "bi_camera.h"

#define BI_CAMERA_YAW_SPEED 108.0f
#define BI_CAMERA_PITCH_SPEED 72.0f
#define BI_CAMERA_PITCH_MIN -65.0f
#define BI_CAMERA_PITCH_MAX 65.0f

void bi_camera_init(BiCamera *camera, float yaw, float pitch)
{
    camera->yaw = yaw;
    camera->pitch = pitch;
}

void bi_camera_update(BiCamera *camera, const BiInput *input,
                      float delta_seconds)
{
    camera->yaw += input->look_x * BI_CAMERA_YAW_SPEED * delta_seconds;
    camera->pitch += input->look_y * BI_CAMERA_PITCH_SPEED * delta_seconds;

    while (camera->yaw < 0.0f) {
        camera->yaw += 360.0f;
    }
    while (camera->yaw >= 360.0f) {
        camera->yaw -= 360.0f;
    }

    if (camera->pitch < BI_CAMERA_PITCH_MIN) {
        camera->pitch = BI_CAMERA_PITCH_MIN;
    }
    if (camera->pitch > BI_CAMERA_PITCH_MAX) {
        camera->pitch = BI_CAMERA_PITCH_MAX;
    }
}
