#include "../game/joint_scale_cache.h"
#include "../game/library_objects.h"

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 flags;
    Vec3 a, b;
} Dst;

typedef struct {
    Vec3 a, b;
} Src;


void NNSi_G3dGetJointScaleMaya(G3dJointResult *joint, const void *data, u8 *p, int flags) {
    Dst *d = (Dst *)joint;
    const Src *s = data;
    u32 f = p[3];

    if (flags & 4) {
        d->flags |= 1;
        if (f & 2) {
            u32 n = p[1];

            gG3dRenderState->unitScale[n >> 5] |= 1U << (n & 31);
        }
    } else {
        d->a.x = s->a.x;
        d->a.y = s->a.y;
        d->a.z = s->a.z;
        if (f & 2) {
            u32 n = p[1];

            gG3dRenderState->unitScale[n >> 5] &= ~(1U << (n & 31));
            gG3dJointScaleCache.joints[n].inv.x = s->b.x;
            gG3dJointScaleCache.joints[n].inv.y = s->b.y;
            gG3dJointScaleCache.joints[n].inv.z = s->b.z;
        }
    }
    if (f & 1) {
        u32 n = p[2];

        d->flags |= 0x20;
        if (gG3dRenderState->unitScale[n >> 5] & (1U << (n & 31))) {
            d->flags |= 8;
        } else {
            d->b = gG3dJointScaleCache.joints[n].inv;
        }
    }
    d->flags |= 0x10;
}
