/* Scale of one joint, combined with the scale of its parent.
 *
 * gG3dJointScaleCache is one table of 64 records of 24 bytes: the combined scale and its inverse for each
 * joint. A bit set in the render state says that the combined scale of that joint is 1; then
 * nothing is stored for it. */
#include "game/joint_scale_cache.h"
#include <nitro/mi.h>
#include "game/library_objects.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef long long s64;
typedef int fx32;

static inline fx32 mulFx(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b) >> 12);
}

void NNSi_G3dGetJointScaleSi3d(G3dJointResult *joint, const void *data, u8 *command, int flags) {
    const fx32 *s = data;
    u32 cur = command[1];
    u32 parent = command[2];

    if (flags & 4) {
        joint->flags |= G3D_JOINT_SCALE_ONE;
        if (gG3dRenderState->unitScale[parent >> 5] & (1U << (parent & 31))) {
            gG3dRenderState->unitScale[cur >> 5] |= 1U << (cur & 31);
            joint->flags |= G3D_JOINT_SCALE_FACTOR_ONE | G3D_JOINT_INVERSE_PARENT_SCALE_ONE;
        } else {
            Copy32(&gG3dJointScaleCache.joints[parent], &gG3dJointScaleCache.joints[cur], sizeof(ScalePair));
            Copy32(&gG3dJointScaleCache.joints[parent], &joint->parent, sizeof(ScalePair));
        }
    } else {
        joint->scale[0] = s[0];
        joint->scale[1] = s[1];
        joint->scale[2] = s[2];
        if (gG3dRenderState->unitScale[parent >> 5] & (1U << (parent & 31))) {
            Copy32(s, &gG3dJointScaleCache.joints[cur], sizeof(ScalePair));
            gG3dRenderState->unitScale[cur >> 5] &= ~(1U << (cur & 31));
            joint->flags |= G3D_JOINT_SCALE_FACTOR_ONE | G3D_JOINT_INVERSE_PARENT_SCALE_ONE;
        } else {
            gG3dRenderState->unitScale[cur >> 5] &= ~(1U << (cur & 31));
            gG3dJointScaleCache.joints[cur].scale.x = mulFx(s[0], gG3dJointScaleCache.joints[parent].scale.x);
            gG3dJointScaleCache.joints[cur].scale.y = mulFx(s[1], gG3dJointScaleCache.joints[parent].scale.y);
            gG3dJointScaleCache.joints[cur].scale.z = mulFx(s[2], gG3dJointScaleCache.joints[parent].scale.z);
            gG3dJointScaleCache.joints[cur].inv.x = mulFx(s[3], gG3dJointScaleCache.joints[parent].inv.x);
            gG3dJointScaleCache.joints[cur].inv.y = mulFx(s[4], gG3dJointScaleCache.joints[parent].inv.y);
            gG3dJointScaleCache.joints[cur].inv.z = mulFx(s[5], gG3dJointScaleCache.joints[parent].inv.z);
            Copy32(&gG3dJointScaleCache.joints[parent], &joint->parent, sizeof(ScalePair));
        }
    }
}
