/* Ov002_CountInDeck: for player (self&1), if the cf09c counter is
 * positive, walk the row+0x260 packed-id array, calling
 * Card_HasSameName(id, arg1) for each of the row+0x10 (reloaded each
 * iteration) entries, counting nonzero results. Guard just skips the
 * loop (no separate failure value -- count is still 0). */
#include "ov002_core.h"

extern int Card_HasSameName(int first, int second);

int Ov002_CountInDeck(int self, int arg1) {
    int off = (self & 1) * 0x868;
    unsigned int n = *(unsigned int *)((char *)data_ov002_022cf09c + off);
    int i;
    int count = 0;
    i = count;
    if (i < n) {
        struct Ov002Slot *p;
        char *row;
        row = data_ov002_022cf08c + off;
        p = (struct Ov002Slot *)(row + 0x260);
        do {
            if (Card_HasSameName(p->id, arg1) != 0) count++;
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0x10));
    }
    return count;
}
