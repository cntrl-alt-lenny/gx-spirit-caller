#include "../game/texture_vram.h"

typedef unsigned int u32;
typedef struct {
    u32 cur;
    volatile u32 end;
    u32 base;
} Heap;

extern Heap gGfdFrmPlttVramState;

u32 NNS_GfdAllocFrmPlttVram(u32 size, int flag, int direction) {
    u32 result = 0;
    u32 pos, pad, total, next;

    if (size == 0) {
        size = 8;
    } else {
        size = (size + 7) & ~7;
    }
    if (size >= 0x7fff8) {
        return 0;
    }
    switch (direction) {
    case 1:
        pos = gGfdFrmPlttVramState.cur;
        if (flag) {
            pad = (8 - (pos & 7)) & 7;
        } else {
            pad = (16 - (pos & 15)) & 15;
        }
        total = size + pad;
        if (gGfdFrmPlttVramState.end - pos >= total) {
            u32 limit = pos + total;

            if (flag && limit > 0x10000) {
                pos = 0;
            } else {
                result = pos + pad;
                gGfdFrmPlttVramState.cur += total;
                pos = 1;
            }
        } else {
            pos = 0;
        }
        break;
        default: {
            u32 backpad, backtotal;
            u32 back = gGfdFrmPlttVramState.end;

            if (back >= size && (next = back - size, backpad = flag ? next & 7 : next & 15,
                backtotal = size + backpad, back - gGfdFrmPlttVramState.cur >= backtotal)) {
                if (flag && back > 0x10000) {
                    pos = 0;
                } else {
                    result = gGfdFrmPlttVramState.end - backtotal;
                    gGfdFrmPlttVramState.end = result;
                    pos = 1;
                }
            } else {
                pos = 0;
            }
            break;
        }
    }
    if (pos) {
        return ((size >> 3) << 16) | ((result >> 3) & 0xffff);
    }
    return 0;
}
