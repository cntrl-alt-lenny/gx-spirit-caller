typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    unsigned char *p;
    signed char bits;
    unsigned char cur;
} BitReader;

/* One glyph into one tile, at (x, y) from its corner. */
typedef struct GlyphTile {
    u8 *dst;
    u8 *src;
    int x, y, w, h;
    int stride, bits, bpp;
    u32 base;
} GlyphTile;

extern int NNSi_G2dBitReaderRead(BitReader *s, int n);

static inline void BitReader_Init(BitReader *r, u8 *src) {
    r->p = src;
    r->bits = 0;
    r->cur = 0;
}

/* Draw one 8x8 tile's worth of a packed glyph into a 4bpp or 8bpp tile. */
void LetterChar(GlyphTile *a) {
    int x = a->x;
    int y = a->y;
    u32 left, right;
    int top, bottom;
    int offset;
    u8 *src;
    int stride;
    int bpp;
    u32 pos;
    u32 base, base4;
    u32 lo, hi;
    int bits;

    left = x >= 0 ? x : 0;
    top = y >= 0 ? y : 0;
    right = x + a->w >= 8 ? 8 : x + a->w;
    bottom = y + a->h >= 8 ? 8 : y + a->h;
    y = -(y > 0 ? 0 : y);
    x = -(x > 0 ? 0 : x);
    stride = a->stride;
    bits = a->bits;
    offset = y * stride + bits * x;
    src = a->src;
    bpp = a->bpp;
    left *= bpp;
    right *= bpp;
    if (bpp == 4) {
        u32 *dst = (u32 *)a->dst + top;
        u32 *end = (u32 *)a->dst + bottom;

        base4 = a->base;
        for (; dst < end; dst++) {
            BitReader reader;
            u32 word = *dst;

            BitReader_Init(&reader, src + (u32)offset / 8);
            NNSi_G2dBitReaderRead(&reader, offset % 8);
            for (pos = left; pos < right; pos += 4) {
                u32 value = NNSi_G2dBitReaderRead(&reader, bits);

                if (value != 0) {
                    word = (word & ~(0xf << pos)) | ((base4 + value) << pos);
                }
            }
            *dst = word;
            offset += stride;
        }
    } else {
        u32 *dst = (u32 *)a->dst + top * 2;
        u32 *end = (u32 *)a->dst + bottom * 2;

        base = a->base;
        for (; dst < end; dst += 2) {
            BitReader reader;
            u32 shift;

            lo = dst[0];
            hi = dst[1];
            BitReader_Init(&reader, src + (u32)offset / 8);
            NNSi_G2dBitReaderRead(&reader, offset % 8);
            for (shift = left; shift < right; shift += 8) {
                u32 value = NNSi_G2dBitReaderRead(&reader, bits);

                if (value != 0) {
                    if (shift < 32) {
                        lo = (lo & ~(0xff << shift)) | ((base + value) << shift);
                    } else {
                        u32 s = shift - 32;

                        hi = (hi & ~(0xff << s)) | ((base + value) << s);
                    }
                }
            }
            dst[0] = lo;
            dst[1] = hi;
            offset += stride;
        }
    }
}
