#include <nitro/g3.h>
#include <nnsys/g3d_ge.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Context Context;
typedef struct {
    char pad[0x10];
    u32 flags;
    char pad14[0x18];
    u16 width, height;
} Object;
struct Context {
    u8 *pc;
    int pad4;
    u32 flags;
    char padc[0x34];
    void (*callback)(Context *);
    char pad44[0x55];
    u8 mode;
    char pad9a[0x16];
    Object *obj;
    char padb4[0x24];
    u8 *data;
};

typedef struct {
    char pad[0xfc];
    u32 flags;
} State;

extern int data_021021e0[2];
extern int data_021021e4;
extern int data_02102210[];
extern State gG3dGlobal;
extern int data_021a1998[], data_021a1974[];
extern int *NNS_G3dGlbGetInvV(void);
extern void NNS_G3dGetCurrentMtx(void *a0, void *a1);

static inline u32 packTexCoord(int s, int t) {
    return (u16)(short)(s >> 8) | ((u16)(short)(t >> 8) << 16);
}

void NNSi_G3dFuncSbc_PRJMAP(Context *c) {
    int mode, skip;
    int width, height;
    int initial[12];
    int matrix[16];
    int tmp0, tmp1, tmp2, tmp3;

    if (!(c->flags & 0x200) && (c->flags & 1)) {
        NNS_G3dGetCurrentMtx(initial, 0);
        tmp0 = 0x1e;
        NNS_G3dGeBufferOP_N(0x13, &tmp0, 1);
        if ((c->obj->flags & 0xc0000000) != 0xc0000000) {
            c->obj->flags &= 0x3fffffff;
            c->obj->flags |= 0xc0000000;
            data_021021e0[1] = c->obj->flags;
            NNS_G3dGeBufferOP_N(data_021021e0[0], &data_021021e4, 1);
        }
        mode = c->callback ? c->mode : 0;
        if (mode == 1) {
            c->flags &= ~0x40;
            c->callback(c);
            mode = c->callback ? c->mode : 0;
            skip = c->flags & 0x40;
        } else {
            skip = 0;
        }
        if (!skip) {
            width = c->obj->width;
            height = c->obj->height;
            data_02102210[0] = width << 15;
            data_02102210[5] = (-height) << 15;
            data_02102210[12] = width << 15;
            data_02102210[13] = height << 15;
            NNS_G3dGeBufferOP_N(0x16, data_02102210, 0x10);
        }
        if (mode == 2) {
            c->flags &= ~0x40;
            c->callback(c);
            mode = c->callback ? c->mode : 0;
            skip = c->flags & 0x40;
        } else {
            skip = 0;
        }
        if (!skip) {
            u8 *base = c->data;
            u8 *table = base + 4 + *(u16 *)(base + 10);
            u8 *entry = base + *(u32 *)(table + *(u16 *)table * c->pc[1] + 4);
            u16 flags = *(u16 *)(entry + 0x1e);

            if (flags & 0x2000) {
                u8 *p = entry + 0x2c;

                if (!(flags & 2)) {
                    p += 8;
                }
                if (!(flags & 4)) {
                    p += 4;
                }
                if (!(flags & 8)) {
                    p += 8;
                }
                NNS_G3dGeBufferOP_N(0x18, p, 0x10);
            }
        }
        if (mode == 3) {
            c->flags &= ~0x40;
            c->callback(c);
            skip = c->flags & 0x40;
        } else {
            skip = 0;
        }
        if (!skip) {
            if (gG3dGlobal.flags & 1) {
                NNS_G3dGeBufferOP_N(0x1c, data_021a1998, 3);
                NNS_G3dGeBufferOP_N(0x1a, data_021a1974, 9);
                NNS_G3dGeBufferOP_N(0x19, initial, 12);
            } else if (gG3dGlobal.flags & 2) {
                NNS_G3dGeBufferOP_N(0x19, initial, 12);
            } else {
                NNS_G3dGeBufferOP_N(0x19, NNS_G3dGlbGetInvV(), 12);
                NNS_G3dGeBufferOP_N(0x19, initial, 12);
            }
            NNS_G3dGeFlushBuffer();
            *(int *)0x04000440 = 0;
            *(int *)0x04000444 = 0;
            *(int *)0x04000454 = 0;
            while (G3X_GetClipMtx(matrix)) {
            }
            *(int *)0x04000448 = 1;
            *(int *)0x04000440 = 3;
            NNS_G3dGeBufferOP_N(0x16, matrix, 0x10);
            tmp1 = packTexCoord(matrix[12] >> 4, matrix[13] >> 4);
            NNS_G3dGeBufferOP_N(0x22, &tmp1, 1);
        }
        tmp2 = 2;
        NNS_G3dGeBufferOP_N(0x10, &tmp2, 1);
        tmp3 = 0x1e;
        NNS_G3dGeBufferOP_N(0x14, &tmp3, 1);
    }
    c->pc += 3;
}
