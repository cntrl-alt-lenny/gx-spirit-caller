/* NNS_G2dUnpackNCE: turn the offsets in a loaded table header into pointers:
 * rebase f4, every entry's f4 (by the base GetPtrOamArrayHead_ computes), the
 * block at fc and the pointer at f14. */
#include <nnsys/g2d.h>

typedef struct {
    unsigned short count;
    unsigned short flags;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
} Hdr;

typedef struct {
    int f0;
    int f4;
} Item;

extern int GetPtrOamArrayHead_(Hdr *manager);
extern void UnPackExtendedData_(int p);

void NNS_G2dUnpackNCE(Hdr *h) {
    int base;
    unsigned short i;

    h->f4 = h->f4 + (int)h;
    base = GetPtrOamArrayHead_(h);
    for (i = 0; i < h->count; i++) {
        Item *it = NNS_G2dGetCellDataByIdx(h, i);

        it->f4 = it->f4 + base;
    }
    if (h->fc != 0) {
        Item *b;

        h->fc = h->fc + (int)h;
        b = (Item *)h->fc;
        b->f4 = b->f4 + (int)b;
        h->fc = (int)b;
    }
    if (h->f14 != 0) {
        h->f14 = h->f14 + (int)h;
        UnPackExtendedData_(h->f14);
    }
}
