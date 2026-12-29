/* Turn the offsets in the loaded cell bank into pointers. */
#include "../game/sprite_cell.h"
#include "../game/cell_animation.h"
#include <nnsys/g2d.h>
#include "../game/library_objects.h"

extern void UnPackExtendedData_(void *p);

void NNS_G2dUnpackNCE(G2dCellBank *h) {
    int base;
    unsigned short i;

    h->cells += (int)h;
    base = GetPtrOamArrayHead_(h);
    for (i = 0; i < h->cellCount; i++) {
        SpriteCell *it = NNS_G2dGetCellDataByIdx(h, i);

        it->parts = (CellPart *)((int)it->parts + base);
    }
    if (h->transfer != 0) {
        G2dCellTransferData *transfer;

        h->transfer = (G2dCellTransferData *)((int)h->transfer + (int)h);
        transfer = h->transfer;
        transfer->cells = (G2dCellTransfer *)((int)transfer->cells + (int)transfer);
        h->transfer = transfer;
    }
    if (h->extendedData != 0) {
        h->extendedData = (void *)((int)h->extendedData + (int)h);
        UnPackExtendedData_(h->extendedData);
    }
}
