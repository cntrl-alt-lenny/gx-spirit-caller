#include "game/model_callbacks.h"

void NNSi_G3dGetJointScaleBasic(G3dJointResult *obj, const void *data, unsigned char *arg, int mask) {
    const int *src = data;

    if (mask & 4) {
        obj->flags |= G3D_JOINT_SCALE_ONE;
    } else {
        obj->scale[0] = src[0];
        obj->scale[1] = src[1];
        obj->scale[2] = src[2];
    }
    obj->flags |= G3D_JOINT_SCALE_FACTOR_ONE | G3D_JOINT_INVERSE_PARENT_SCALE_ONE;
}
