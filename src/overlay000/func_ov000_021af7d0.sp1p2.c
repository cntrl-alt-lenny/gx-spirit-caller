/* func_ov000_021af7d0: shift the hue, the saturation or the brightness of a 256-colour palette,
 * back and forth between two values. */
typedef unsigned short u16;

struct State {
    int unk0;
    void *resource;
    u16 *palette;
    char pad[0x20];
    unsigned flags;
};

extern struct State data_ov000_021c7594;
extern u16 data_ov000_021c7840[];
extern u16 data_ov000_021c7a40[];
extern short data_020bef80[];
extern char *func_0201d620(void *, unsigned int);
extern void func_ov000_021aaee4(int r, int g, int b, int *h, int *s, int *v);
extern void func_ov000_021ab01c(int *r, int *g, int *b, int h, int s, int v);

static inline void unpack(u16 colour, int *r, int *g, int *b)
{
    *r = colour & 31;
    *g = (colour >> 5) & 31;
    *b = (colour >> 10) & 31;
}

/* 0 to 31 becomes 0 to 255, in fx32. The compiler of this file (2.0/sp1p2) has a bug here: it turns
 * value << 12 times 255 into (value << 20) - (value << 12) and loses the second shift, so the
 * original subtracts a register that nothing sets. 2.0/sp1p5 compiles it correctly. */
static inline int expand(int value)
{
    return (value << 12) * 255 / 31;
}

void func_ov000_021af7d0(int alt, int mode, int start, int end, int phase)
{
    struct State *state = &data_ov000_021c7594;
    u16 *src, *dst;
    int r, g, b, h, s, v;
    int i, offset, mid, half, angle, sine;

    if (alt) {
        if (!(state->flags << 8 >> 31)) return;
    } else {
        if (!state->palette || state->resource) return;
    }
    src = alt ? data_ov000_021c7840 : state->palette;
    dst = alt ? data_ov000_021c7a40 : (u16 *)(func_0201d620(state->resource, 0x50414c54) + 12);
    angle = (phase >> 12) * 65535 / 255;
    half = (end - start) >> 1;
    mid = start + half;
    sine = data_020bef80[(angle >> 4) * 2];
    if (half < 0) half = -half;
    offset = mid + (int)(((long long)half * sine + 0x800) >> 12);

    for (i = 0; i < 256; i++) {
        unpack(*src, &r, &g, &b);
        func_ov000_021aaee4(expand(r), expand(g), expand(b), &h, &s, &v);
        switch (mode) {
        case 0:
            h += offset;
            if (h > 0x168000) h -= 0x168000;
            break;
        case 1:
            s += offset;
            if (s > 0x1000) s -= 0x1000;
            break;
        case 2:
            v += offset;
            if (v > 0x1000) v = 0x1000;
            else if (v < 0) v = 0;
            break;
        }
        func_ov000_021ab01c(&r, &g, &b, h, s, v);
        *dst = ((r * 31 / 255 >> 12) & 31) |
               ((u16)(((b * 31 / 255 >> 12) & 31) << 10) | (((g * 31 / 255 >> 12) & 31) << 5));
        src++;
        dst++;
    }
    if (alt) state->flags |= 0x400000;
    else state->flags |= 0x200000;
}
