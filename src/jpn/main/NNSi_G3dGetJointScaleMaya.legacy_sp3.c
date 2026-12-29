#include "../game/joint_scale_cache.h"
#include "../game/library_objects.h"

typedef unsigned int u32;
typedef unsigned char u8;

void NNSi_G3dGetJointScaleMaya(G3dJointResult *joint, const void *data, u8 *p, int flags) {
    const ScalePair *s = data;
    u32 f = p[3];

    if (flags & 4) {
        joint->flags |= 1;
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
            joint->flags |= 8;
        } else {
            joint->parentInverse = gG3dJointScaleCache.joints[n].inv;
        }
    }
    joint->flags |= 0x10;
}
