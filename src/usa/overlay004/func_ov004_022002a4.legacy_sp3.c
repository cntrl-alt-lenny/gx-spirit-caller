/* func_ov004_022002a4: reserve a run of character blocks on one screen. Looks
 * for a gap from the front or the back of that screen's sorted list and links
 * the new block in there; halts if there is no room. The position found is
 * also written to outPos. */

#include "ov004_wifi.h"

UiTiles *func_ov004_022002a4(int screen, int size, int fromHead, int *outPos) {
    UiTiles *block;
    UiTiles *cur;
    u32 irq;
    int count;

    block = func_ov004_021fe6b4(data_ov004_02293a54[screen].pool);
    count = ((size + 3) & ~3) >> 2;
    block->count = count;
    irq = OS_DisableIrqMask(1);

    if (fromHead) {
        for (cur = &data_ov004_02293a54[screen].first;
             cur != &data_ov004_02293a54[screen].last;) {
            UiTiles *next = cur->next;
            int start = cur->tile + cur->count;
            int end = next->tile;

            if (start + count <= end) {
                block->tile = start;
                func_ov004_021fffc4(next, block);
                break;
            }
            cur = next;
        }
        if (cur == &data_ov004_02293a54[screen].last) {
            func_02093b08();
        }
    } else {
        for (cur = &data_ov004_02293a54[screen].last;
             cur != &data_ov004_02293a54[screen].first;) {
            UiTiles *prev = cur->prev;
            int start = prev->tile + prev->count;
            int end = cur->tile - count;

            if (end >= start) {
                block->tile = end;
                func_ov004_021fffc4(cur, block);
                break;
            }
            cur = prev;
        }
        if (cur == &data_ov004_02293a54[screen].first) {
            func_02093b08();
        }
    }
    *outPos = block->tile;
    OS_EnableIrqMask(irq);
    return block;
}
