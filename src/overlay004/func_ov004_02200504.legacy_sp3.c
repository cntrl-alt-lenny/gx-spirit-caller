/* func_ov004_02200504: reserve a run of character blocks on one screen. Looks
 * for a gap from the front or the back of that screen's sorted list and links
 * the new block in there; halts if there is no room. The position found is
 * also written to outPos. */

#include "ov004_wifi.h"

UiTiles *func_ov004_02200504(int screen, int size, int fromHead, int *outPos) {
    UiTiles *block;
    UiTiles *cur;
    u32 irq;
    int count;

    block = func_ov004_021fe914(data_ov004_02293cb4[screen].pool);
    count = ((size + 3) & ~3) >> 2;
    block->count = count;
    irq = OS_DisableIrqMask(1);

    if (fromHead) {
        for (cur = &data_ov004_02293cb4[screen].first;
             cur != &data_ov004_02293cb4[screen].last;) {
            UiTiles *next = cur->next;
            int start = cur->tile + cur->count;
            int end = next->tile;

            if (start + count <= end) {
                block->tile = start;
                func_ov004_02200224(next, block);
                break;
            }
            cur = next;
        }
        if (cur == &data_ov004_02293cb4[screen].last) {
            func_02093bfc();
        }
    } else {
        for (cur = &data_ov004_02293cb4[screen].last;
             cur != &data_ov004_02293cb4[screen].first;) {
            UiTiles *prev = cur->prev;
            int start = prev->tile + prev->count;
            int end = cur->tile - count;

            if (end >= start) {
                block->tile = end;
                func_ov004_02200224(cur, block);
                break;
            }
            cur = prev;
        }
        if (cur == &data_ov004_02293cb4[screen].first) {
            func_02093bfc();
        }
    }
    *outPos = block->tile;
    OS_EnableIrqMask(irq);
    return block;
}
