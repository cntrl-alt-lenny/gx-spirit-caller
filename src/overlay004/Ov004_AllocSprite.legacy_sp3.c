#include "ov004_wifi.h"

/* Reserves `count` hardware entries that follow each other. Sprites with lower entries are in
 * front, so the caller says from which end to look. The program stops if there is no room. */
UiSprite *Ov004_AllocSprite(int display, int count, int fromStart) {
    UiSprite *sprite;
    UiSprite *cur;
    u32 irq;

    sprite = Ov004_TakeFromPool(gOv004_Sprites[display].pool);
    irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (fromStart) {
        for (cur = &gOv004_Sprites[display].first; cur != &gOv004_Sprites[display].last;) {
            UiSprite *next = cur->next;
            UiOam *freeStart = cur->oam + cur->count;
            UiOam *freeEnd = next->oam;

            if (freeStart + count <= freeEnd) {
                sprite->oam = freeStart;
                Ov004_InsertNode(next, sprite);
                break;
            }
            cur = next;
        }
        if (cur == &gOv004_Sprites[display].last) {
            OS_HaltForever();
        }
    } else {
        for (cur = &gOv004_Sprites[display].last; cur != &gOv004_Sprites[display].first;) {
            UiSprite *prev = cur->prev;
            UiOam *freeStart = prev->oam + prev->count;
            UiOam *freeEnd = cur->oam - count;

            if (freeEnd >= freeStart) {
                sprite->oam = freeEnd;
                Ov004_InsertNode(cur, sprite);
                break;
            }
            cur = prev;
        }
        if (cur == &gOv004_Sprites[display].first) {
            OS_HaltForever();
        }
    }
    OS_EnableIrqMask(irq);
    sprite->count = count;
    return sprite;
}
