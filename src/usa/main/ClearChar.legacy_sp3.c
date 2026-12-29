#include "../game/font_drawing.h"
#include <nitro/mi.h>

typedef struct {
    unsigned int lo, hi;
} GlyphRow;

void ClearChar(unsigned char *base, int off, int idx, int w, int n, unsigned int val, int unit) {
    if (w == 8 && n == 8) {
        MIi_CpuClearFast(val, base, unit << 3);
        return;
    }
    if (unit == 4) {
        unsigned int s = off * 4;
        unsigned int r = 32 - (s + w * 4);
        unsigned int m;
        unsigned int v;
        unsigned int *p, *end;
        unsigned int c;

        m = ((~0u >> s) << (r + s)) >> r;
        p = (unsigned int *)base + idx;
        end = p + n;
        v = val & m;
        c = ~m;
        for (; p < end; p++) {
            *p = v | (*p & c);
        }
    } else {
        unsigned int hi;
        unsigned int lo;
        unsigned int vl;
        unsigned int vh;
        GlyphRow *p;
        GlyphRow *end;
        unsigned int left;
        unsigned int cl;
        unsigned int ch;
        unsigned int s = off * 8;
        unsigned int r = 64 - (s + w * 8);

        left = ~0u >> s;
        if (r >= 32) {
            unsigned int t = r - 32;

            lo = (left << (s + t)) >> t;
        } else {
            lo = left << s;
        }
        hi = ~0u << r;
        if (s >= 32) {
            s -= 32;
            hi = (hi >> (s + r)) << s;
        } else {
            hi = hi >> r;
        }
        p = (GlyphRow *)base + idx;
        end = p + n;
        vl = val & lo;
        vh = val & hi;
        cl = ~lo;
        ch = ~hi;
        for (; p < end; p++) {
            p->lo = vl | (p->lo & cl);
            p->hi = vh | (p->hi & ch);
        }
    }
}
