/* NNSi_G3dGetJointScaleSi3d: scale of one joint, combined with the scale of its parent.
 *
 * data_021a2920 is one table of 64 records of 24 bytes: the combined scale and its inverse for each
 * joint. A bit set in the render state says that the combined scale of that joint is 1; then
 * nothing is stored for it. */
#include <nitro/mi.h>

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

extern State *data_021a1b1c;
extern ScaleCache data_021a2920;

static inline fx32 mulFx(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b) >> 12);
}

void NNSi_G3dGetJointScaleSi3d(Result *result, const fx32 *s, const u8 *command, u32 flags) {
    u32 cur = command[1];
    u32 parent = command[2];

    if (flags & 4) {
        result->flags |= 1;
        if (data_021a1b1c->bits[parent >> 5] & (1U << (parent & 31))) {
            data_021a1b1c->bits[cur >> 5] |= 1U << (cur & 31);
            result->flags |= 0x18;
        } else {
            Copy32(&data_021a2920.joints[parent], &data_021a2920.joints[cur], sizeof(ScalePair));
            Copy32(&data_021a2920.joints[parent], &result->parent, sizeof(ScalePair));
        }
    } else {
        result->scale.x = s[0];
        result->scale.y = s[1];
        result->scale.z = s[2];
        if (data_021a1b1c->bits[parent >> 5] & (1U << (parent & 31))) {
            Copy32(s, &data_021a2920.joints[cur], sizeof(ScalePair));
            data_021a1b1c->bits[cur >> 5] &= ~(1U << (cur & 31));
            result->flags |= 0x18;
        } else {
            data_021a1b1c->bits[cur >> 5] &= ~(1U << (cur & 31));
            data_021a2920.joints[cur].scale.x = mulFx(s[0], data_021a2920.joints[parent].scale.x);
            data_021a2920.joints[cur].scale.y = mulFx(s[1], data_021a2920.joints[parent].scale.y);
            data_021a2920.joints[cur].scale.z = mulFx(s[2], data_021a2920.joints[parent].scale.z);
            data_021a2920.joints[cur].inv.x = mulFx(s[3], data_021a2920.joints[parent].inv.x);
            data_021a2920.joints[cur].inv.y = mulFx(s[4], data_021a2920.joints[parent].inv.y);
            data_021a2920.joints[cur].inv.z = mulFx(s[5], data_021a2920.joints[parent].inv.z);
            Copy32(&data_021a2920.joints[parent], &result->parent, sizeof(ScalePair));
        }
    }
}
