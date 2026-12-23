/* func_ov000_021afb10: turn the hue of the 256-colour palette a little further at each call. */
typedef unsigned short u16;

struct State {
    int unk0;
    void *resource;
    u16 *palette;
    char padc[0xc];
    int hue;
    char pad1c[0x10];
    unsigned flags;
};

extern int data_ov000_021c758c[];
extern struct State data_ov000_021c7594;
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

void func_ov000_021afb10(void)
{
    struct State *state = &data_ov000_021c7594;
    u16 *src, *dst;
    int r, g, b, h, s, v;
    int i, hue;

    if (!data_ov000_021c758c[3]) return;
    src = state->palette;
    dst = (u16 *)(func_0201d620(state->resource, 0x50414c54) + 12);
    hue = state->hue;
    for (i = 0; i < 256; i++) {
        unpack(*src, &r, &g, &b);
        func_ov000_021aaee4(expand(r), expand(g), expand(b), &h, &s, &v);
        h += hue;
        if (h > 0x168000) h -= 0x168000;
        func_ov000_021ab01c(&r, &g, &b, h, s, v);
        *dst = ((r * 31 / 255 >> 12) & 31) |
               ((u16)(((b * 31 / 255 >> 12) & 31) << 10) | (((g * 31 / 255 >> 12) & 31) << 5));
        src++;
        dst++;
    }
    state->flags |= 0x200000;
    hue += 0x5000;
    if (hue > 0x168000) hue -= 0x168000;
    state->hue = hue;
}
