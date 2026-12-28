#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned int u32;

void NNSi_G3dFuncSbc_NODE(G3dRenderState *o) {
    if (!(o->flags & 0x200)) {
        u8 id;
        u8 st;
        int busy;

        o->unkac = o->pc[1];
        id = o->unkac;
        o->flags |= 4;
        o->unkb8 = &o->unk184;
        if (o->callback[G3D_SBC_NODE] != 0) {
            st = o->callbackTiming[G3D_SBC_NODE];
        } else {
            st = 0;
        }
        if (st == 1) {
            o->flags &= ~0x40;
            o->callback[G3D_SBC_NODE](o);
            if (o->callback[G3D_SBC_NODE] != 0) {
                st = o->callbackTiming[G3D_SBC_NODE];
            } else {
                st = 0;
            }
            busy = o->flags & 0x40;
        } else {
            busy = 0;
        }
        if (busy == 0) {
            G3dRenderObj *h = o->renderObj;

            if (h->visAnm == 0 || !(h->visHints[(u32)id >> 5] & (1 << (id & 0x1f))) ||
                !h->unk1c(o->unkb8, h->visAnm, id)) {
                *o->unkb8 = o->pc[2] & 1;
            }
        }
        if (st == 2) {
            o->flags &= ~0x40;
            o->callback[G3D_SBC_NODE](o);
            if (o->callback[G3D_SBC_NODE] != 0) {
                st = o->callbackTiming[G3D_SBC_NODE];
            } else {
                st = 0;
            }
            busy = o->flags & 0x40;
        } else {
            busy = 0;
        }
        if (busy == 0) {
            if (*o->unkb8 != 0) {
                o->flags |= 1;
            } else {
                o->flags &= ~1;
            }
        }
        if (st == 3) {
            o->flags &= ~0x40;
            o->callback[G3D_SBC_NODE](o);
        }
    }
    o->pc += 3;
}
