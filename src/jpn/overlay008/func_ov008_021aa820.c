#include "../game/ov008_core.h"

/* Takes the copies that were bought out of the stock and forgets the orders. */
void Ov008_RemoveBoughtCopies(void) {
    Pack *pack = gOv008_Shop.packs;
    int i;

    for (i = 0; i < PACKS; i++) {
        pack->stock -= Ov008_GetOrderedCount(i);
        pack->ordered[0] = 0;
        pack->ordered[1] = 0;
        pack->opened[0] = 0;
        pack->opened[1] = 0;
        pack++;
    }
}
