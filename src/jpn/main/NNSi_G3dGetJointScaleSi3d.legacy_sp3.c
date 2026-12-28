/* NNSi_G3dGetJointScaleSi3d: scale of one joint, combined with the scale of its parent.
 *
 * gG3dJointScaleCache is one table of 64 records of 24 bytes: the combined scale and its inverse for each
 * joint. A bit set in the render state says that the combined scale of that joint is 1; then
 * nothing is stored for it. */
#include <nitro/mi.h>
#include "../game/library_objects.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef long long s64;
typedef int fx32;
typedef struct {
    fx32 x, y, z;
} Vec;

typedef struct {
    Vec scale, inv;
} ScalePair;

typedef struct {
    u32 flags;
    Vec scale;
    ScalePair parent;
} Result;

typedef struct {
    u8 pad[0xc4];
    u32 bits[8];
} State;

typedef struct {
    ScalePair joints[64];
} ScaleCache;

extern State *gG3dRenderState;
extern ScaleCache gG3dJointScaleCache;

static inline fx32 mulFx(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b) >> 12);
}

void NNSi_G3dGetJointScaleSi3d(G3dJointResult *joint, const void *data, u8 *command, int flags) {
    Result *result = (Result *)joint;
    const fx32 *s = data;
    u32 cur = command[1];
    u32 parent = command[2];

    if (flags & 4) {
        result->flags |= 1;
        if (gG3dRenderState->bits[parent >> 5] & (1U << (parent & 31))) {
            gG3dRenderState->bits[cur >> 5] |= 1U << (cur & 31);
            result->flags |= 0x18;
        } else {
            Copy32(&gG3dJointScaleCache.joints[parent], &gG3dJointScaleCache.joints[cur], sizeof(ScalePair));
            Copy32(&gG3dJointScaleCache.joints[parent], &result->parent, sizeof(ScalePair));
        }
    } else {
        result->scale.x = s[0];
        result->scale.y = s[1];
        result->scale.z = s[2];
        if (gG3dRenderState->bits[parent >> 5] & (1U << (parent & 31))) {
            Copy32(s, &gG3dJointScaleCache.joints[cur], sizeof(ScalePair));
            gG3dRenderState->bits[cur >> 5] &= ~(1U << (cur & 31));
            result->flags |= 0x18;
        } else {
            gG3dRenderState->bits[cur >> 5] &= ~(1U << (cur & 31));
            gG3dJointScaleCache.joints[cur].scale.x = mulFx(s[0], gG3dJointScaleCache.joints[parent].scale.x);
            gG3dJointScaleCache.joints[cur].scale.y = mulFx(s[1], gG3dJointScaleCache.joints[parent].scale.y);
            gG3dJointScaleCache.joints[cur].scale.z = mulFx(s[2], gG3dJointScaleCache.joints[parent].scale.z);
            gG3dJointScaleCache.joints[cur].inv.x = mulFx(s[3], gG3dJointScaleCache.joints[parent].inv.x);
            gG3dJointScaleCache.joints[cur].inv.y = mulFx(s[4], gG3dJointScaleCache.joints[parent].inv.y);
            gG3dJointScaleCache.joints[cur].inv.z = mulFx(s[5], gG3dJointScaleCache.joints[parent].inv.z);
            Copy32(&gG3dJointScaleCache.joints[parent], &result->parent, sizeof(ScalePair));
        }
    }
}
