#include "../game/library_objects.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef struct {
    u32 x, y, z;
} Vec;

typedef struct {
    u32 flags;
    Vec a, b;
} Dst;

typedef struct {
    Vec a, b;
} Src;

typedef struct {
    u8 pad[0xc4];
    u32 bits[8];
} State;

typedef struct {
    u32 v;
    u32 pad[5];
} Slot;

extern State *gG3dRenderState;
extern Slot gG3dJointScaleCache_InverseX[], gG3dJointScaleCache_InverseY[], gG3dJointScaleCache_InverseZ[];

void NNSi_G3dGetJointScaleMaya(G3dJointResult *joint, const void *data, u8 *p, int flags) {
    Dst *d = (Dst *)joint;
    const Src *s = data;
    u32 f = p[3];

    if (flags & 4) {
        d->flags |= 1;
        if (f & 2) {
            u32 n = p[1];

            gG3dRenderState->bits[n >> 5] |= 1U << (n & 31);
        }
    } else {
        d->a.x = s->a.x;
        d->a.y = s->a.y;
        d->a.z = s->a.z;
        if (f & 2) {
            u32 n = p[1];

            gG3dRenderState->bits[n >> 5] &= ~(1U << (n & 31));
            gG3dJointScaleCache_InverseX[n].v = s->b.x;
            gG3dJointScaleCache_InverseY[n].v = s->b.y;
            gG3dJointScaleCache_InverseZ[n].v = s->b.z;
        }
    }
    if (f & 1) {
        u32 n = p[2];

        d->flags |= 0x20;
        if (gG3dRenderState->bits[n >> 5] & (1U << (n & 31))) {
            d->flags |= 8;
        } else {
            d->b = *(Vec *)&gG3dJointScaleCache_InverseX[n];
        }
    }
    d->flags |= 0x10;
}
