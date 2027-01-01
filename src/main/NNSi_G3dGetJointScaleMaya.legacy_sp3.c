#include "game/joint_scale_cache.h"
#include "game/library_objects.h"

typedef unsigned int u32;
typedef unsigned char u8;

/* Scale of one joint in a model where a child can undo the scale of its parent. p[1] is the joint,
 * p[2] its parent; bit 0 of p[3] asks for the inverse scale of the parent, bit 1 keeps that of this
 * joint for its children. */
void NNSi_G3dGetJointScaleMaya(G3dJointResult *joint, const void *data, u8 *p, int flags) {
    const ScalePair *s = data;
    u32 f = p[3];

    if (flags & 4) {
        joint->flags |= G3D_JOINT_SCALE_ONE;
        if (f & 2) {
            u32 n = p[1];

            gG3dRenderState->unitScale[n >> 5] |= 1U << (n & 31);
        }
    } else {
        joint->scale[0] = s->scale.x;
        joint->scale[1] = s->scale.y;
        joint->scale[2] = s->scale.z;
        if (f & 2) {
            u32 n = p[1];

            gG3dRenderState->unitScale[n >> 5] &= ~(1U << (n & 31));
            gG3dJointScaleCache.joints[n].inv.x = s->inv.x;
            gG3dJointScaleCache.joints[n].inv.y = s->inv.y;
            gG3dJointScaleCache.joints[n].inv.z = s->inv.z;
        }
    }
    if (f & 1) {
        u32 n = p[2];

        joint->flags |= 0x20;
        if (gG3dRenderState->unitScale[n >> 5] & (1U << (n & 31))) {
            joint->flags |= G3D_JOINT_SCALE_FACTOR_ONE;
        } else {
            joint->parentInverse = gG3dJointScaleCache.joints[n].inv;
        }
    }
    joint->flags |= G3D_JOINT_INVERSE_PARENT_SCALE_ONE;
}
