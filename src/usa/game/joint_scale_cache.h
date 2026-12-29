#ifndef GAME_JOINT_SCALE_CACHE_H_
#define GAME_JOINT_SCALE_CACHE_H_

#include <nitro/vec.h>

typedef struct {
    Vec3 scale, inv;
} ScalePair;

typedef struct {
    ScalePair joints[64];
} ScaleCache;

extern ScaleCache gG3dJointScaleCache;

#endif
