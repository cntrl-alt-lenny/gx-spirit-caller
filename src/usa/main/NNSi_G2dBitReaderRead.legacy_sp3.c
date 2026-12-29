#include "game/glyph_reader.h"

int NNSi_G2dBitReaderRead(GlyphBitReader *s, int n) {
    int bits = s->bitsLeft;
    unsigned int cur = s->current;
    unsigned int r;
    int k;

    if (bits < n) {
        unsigned char *p = s->next;
        k = n - bits;
        s->next = p + 1;
        r = cur << k;
        s->current = *p;
        s->bitsLeft = 8;
        r |= NNSi_G2dBitReaderRead(s, k);
    } else {
        k = bits - n;
        r = cur >> k;
        s->bitsLeft = k;
    }
    return r & (0xff >> (8 - n));
}
