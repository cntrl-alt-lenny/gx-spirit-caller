#include "ov004_wifi.h"

/* Reserves tiles for text on sprites, in steps of four. The program stops if there is no room. */
UiTiles *Ov004_AllocTiles(int display, int size, int fromStart, int *outTile) {
    UiTiles *tiles;
    UiTiles *cur;
    u32 irq;
    int count;

    tiles = Ov004_TakeFromPool(gOv004_Tiles[display].pool);
    count = ((size + 3) & ~3) >> 2;
    tiles->count = count;
    irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (fromStart) {
        for (cur = &gOv004_Tiles[display].first; cur != &gOv004_Tiles[display].last;) {
            UiTiles *next = cur->next;
            int freeStart = cur->tile + cur->count;
            int freeEnd = next->tile;

            if (freeStart + count <= freeEnd) {
                tiles->tile = freeStart;
                Ov004_InsertNode(next, tiles);
                break;
            }
            cur = next;
        }
        if (cur == &gOv004_Tiles[display].last) {
            OS_HaltForever();
        }
    } else {
        for (cur = &gOv004_Tiles[display].last; cur != &gOv004_Tiles[display].first;) {
            UiTiles *prev = cur->prev;
            int freeStart = prev->tile + prev->count;
            int freeEnd = cur->tile - count;

            if (freeEnd >= freeStart) {
                tiles->tile = freeEnd;
                Ov004_InsertNode(cur, tiles);
                break;
            }
            cur = prev;
        }
        if (cur == &gOv004_Tiles[display].first) {
            OS_HaltForever();
        }
    }
    *outTile = tiles->tile;
    OS_EnableIrqMask(irq);
    return tiles;
}
