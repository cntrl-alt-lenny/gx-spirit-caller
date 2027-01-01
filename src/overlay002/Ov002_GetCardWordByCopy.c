#include "game/ov002_card_search.h"

typedef unsigned short u16;

/* The card word of a copy, wherever it is, or 0 when it is nowhere (place 0x1000).
 * A place has the player in bits 0-7, the area in 8-15 and the index from 16 on. */
void *Ov002_GetCardWordByCopy(int copy) {
    int v = Ov002_FindCard(copy);
    if (v == 0x1000) {
        return 0;
    }
    {
        u16 lo = (u16)v;
        int b1 = ((int)lo >> 8) & 0xff;
        u16 hi = (u16)((unsigned int)v >> 16);
        int b0 = v & 0xff;
        return Ov002_GetCardWord(b0, b1, (int)hi);
    }
}
