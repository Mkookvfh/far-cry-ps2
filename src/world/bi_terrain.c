#include <math.h>

#include "bi_terrain.h"

float bi_terrain_height(float x, float z)
{
    float nx = (x - 320.0f) / 218.0f;
    float nz = (z - 224.0f) / 164.0f;
    float d = nx * nx + nz * nz;
    float hill = 24.0f * (1.0f - d);
    float peak_dx = (x - 310.0f) / 76.0f;
    float peak_dz = (z - 148.0f) / 58.0f;
    float peak = 17.0f * expf(-(peak_dx * peak_dx + peak_dz * peak_dz));

    if (d > 1.0f) {
        return -2.5f;
    }
    if (hill < 0.0f) {
        hill = 0.0f;
    }
    return 1.5f + hill + peak;
}
