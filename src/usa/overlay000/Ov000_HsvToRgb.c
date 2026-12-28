#include "../game/ov000_story.h"

/* h is in degrees, s and v go from 0 to 1, all with 12 fraction bits. */
void Ov000_HsvToRgb(int *r, int *g, int *b, int h, int s, int v) {
    int part, low, falling, rising;

    if (s < 0) {
        s = 0;
    }
    if (s > FX(1)) {
        s = FX(1);
    }
    if (v < 0) {
        v = 0;
    }
    if (v > FX(1)) {
        v = FX(1);
    }
    h %= FX(360);
    if (h < 0) {
        h += FX(360);
    }
    h /= 60;                        /* in sixths of the circle */
    part = h & 0xfff;               /* how far into the sixth */
    low = FX_MUL(v, FX(1) - s) << 8;

    falling = FX_MUL(v, FX(1) - FX_MUL(s, part));
    falling <<= 8;
    rising = FX_MUL(v, FX(1) - FX_MUL(s, FX(1) - part));
    rising <<= 8;
    v *= 255;
    switch ((h & 0x7ffff000) >> 12) {
    case 0:
        *r = v;
        *g = rising;
        *b = low;
        break;
    case 1:
        *r = falling;
        *g = v;
        *b = low;
        break;
    case 2:
        *r = low;
        *g = v;
        *b = rising;
        break;
    case 3:
        *r = low;
        *g = falling;
        *b = v;
        break;
    case 4:
        *r = rising;
        *g = low;
        *b = v;
        break;
    case 5:
        *r = v;
        *g = low;
        *b = falling;
        break;
    }
}
