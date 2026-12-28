/* Turn the offsets in the loaded cell bank into pointers. */
#include <nnsys/g2d.h>
#include "../game/library_objects.h"

typedef struct {
    int f0;
    int f4;
} Item;

extern int GetPtrOamArrayHead_(G2dCellBank *manager);
extern void UnPackExtendedData_(void *p);

void NNS_G2dUnpackNCE(G2dCellBank *h) {
    int base;
    unsigned short i;

    h->cells += (int)h;
    base = GetPtrOamArrayHead_(h);
    for (i = 0; i < h->cellCount; i++) {
        Item *it = NNS_G2dGetCellDataByIdx(h, i);

        it->f4 = it->f4 + base;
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
