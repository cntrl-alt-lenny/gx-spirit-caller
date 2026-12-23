/* func_ov004_021fe510: reserve a run of sprite entries on one screen. Looks for
 * a gap from the front or the back of that screen's sorted list and links the
 * new block in there; halts if there is no room. */

#include "ov004_wifi.h"

UiSprite *func_ov004_021fe510(int screen, int count, int fromHead) {
    UiSprite *block;
    UiSprite *cur;
    u32 irq;

    block = func_ov004_021fe914(data_ov004_02293c74[screen].pool);
    irq = OS_DisableIrqMask(1);

    if (fromHead) {
        for (cur = &data_ov004_02293c74[screen].first;
             cur != &data_ov004_02293c74[screen].last;) {
            UiSprite *next = cur->next;
            UiOam *start = cur->oam + cur->count;
            UiOam *end = next->oam;

            if (start + count <= end) {
                block->oam = start;
                func_ov004_02200224(next, block);
                break;
            }
            cur = next;
        }
        if (cur == &data_ov004_02293c74[screen].last) {
            func_02093bfc();
        }
    } else {
        for (cur = &data_ov004_02293c74[screen].last;
             cur != &data_ov004_02293c74[screen].first;) {
            UiSprite *prev = cur->prev;
            UiOam *start = prev->oam + prev->count;
            UiOam *end = cur->oam - count;

            if (end >= start) {
                block->oam = end;
                func_ov004_02200224(cur, block);
                break;
            }
            cur = prev;
        }
        if (cur == &data_ov004_02293c74[screen].first) {
            func_02093bfc();
        }
    }
    OS_EnableIrqMask(irq);
    block->count = count;
    return block;
}
