typedef unsigned int u32;
static inline u32 readword(u32 src) {
    u32 a = (u32)src;
    u32 shift = (a & 3) * 8;
    const u32 *p = (const u32 *)(a & ~3);
    return (p[0] >> shift) | (p[1] << (32 - shift));
}
static inline u32 pixels(u32 x) {
    x |= (x & 0x77777777) + 0x44444444;
    return (x & 0x88888888) >> 3;
}
static inline u32 mask(u32 x) {
    x |= (x & 0x77777777) + 0x77777777;
    x = (x & 0x88888888) >> 3;
    return (x + 0x77777777) ^ 0x88888888;
}
typedef struct { u32 rows[8]; } Tile;
void func_02002538(u32 src, int x, int y, int count, int stride, Tile *dst, int step) {
    int i;
    int offset = x & 7;
    int shift = offset * 4;

    if (count + 2 + offset > 16) {
        for (i = 0; i < count; i++) {
            u32 a = pixels(readword(src));
            u32 b = pixels(readword(src + 4)) & (0xffffffffU >> (32 - (count - 8) * 4));
            b = b | ((a >> 28) | (a >> 24) | (b << 4) | (b << 8));
            a = a | ((a << 4) | (a << 8));
            u32 *out = &dst[stride * (y >> 3) + (x >> 3)].rows[y & 7];
            u32 left = a << shift;
            u32 leftMask = mask(left);
            out[0] = left | (out[0] & leftMask);
            u32 middle = (a >> (32 - shift)) | (b << shift);
            u32 middleMask = mask(middle);
            out[8] = middle | (out[8] & middleMask);
            u32 right = b >> (32 - shift);
            u32 rightMask = mask(right);
            out[16] = right | (out[16] & rightMask);
            src += step;
            y++;
        }
    } else {
        for (i = 0; i < count; i++) {
            u32 a = pixels(readword(src));
            u32 b = pixels(readword(src + 4)) & (0xffffffffU >> (32 - (count - 8) * 4));
            b = b | ((a >> 28) | (a >> 24) | (b << 4) | (b << 8));
            a = a | ((a << 4) | (a << 8));
            u32 *out = &dst[stride * (y >> 3) + (x >> 3)].rows[y & 7];
            u32 left = a << shift;
            u32 leftMask = mask(left);
            out[0] = left | (out[0] & leftMask);
            u32 middle = (a >> (32 - shift)) | (b << shift);
            u32 middleMask = mask(middle);
            out[8] = middle | (out[8] & middleMask);
            src += step;
            y++;
        }
    }
}
