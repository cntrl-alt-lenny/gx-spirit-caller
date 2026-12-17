typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 rows[8]; } Tile;
extern u16 data_020b4680[];
extern u32 data_02102c7c[];

static inline u32 readword(u32 src) {
    u32 shift = (src & 3) * 8;
    const u32 *p = (const u32 *)(src & ~3);
    return (p[0] >> shift) | (p[1] << (32 - shift));
}
static inline u32 expand(u8 v) {
    u8 high = (v & 0xf0) >> 4;
    u8 low = v & 0xf;
    return data_020b4680[high] | (data_020b4680[low] << 16);
}
static inline u32 mask(u32 x) {
    x |= (x & 0x77777777) + 0x77777777;
    x = (x & 0x88888888) >> 3;
    return (x + 0x77777777) ^ 0x88888888;
}
void func_02002c3c(u32 src, int x, int y, int count, int stride, Tile *dst, int step) {
    int i;
    u32 color = data_02102c7c[4] ? data_02102c7c[1] : data_02102c7c[2];
    int offset = x & 7;
    int shift = offset * 4;

    if (count + offset > 16) {
        for (i = 0; i < count; i++) {
            u16 v = readword(src) & (0xffff >> ((2 - step) * 8));
            u32 a = expand(v) * color;
            u32 b = expand(v >> 8) * color;
            u32 *out = &dst[stride * (y >> 3) + (x >> 3)].rows[y & 7];
            y++;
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
        }
    } else {
        for (i = 0; i < count; i++) {
            u16 v = readword(src) & (0xffff >> ((2 - step) * 8));
            u32 a = expand(v) * color;
            u32 b = expand(v >> 8) * color;
            u32 *out = &dst[stride * (y >> 3) + (x >> 3)].rows[y & 7];
            y++;
            u32 left = a << shift;
            u32 leftMask = mask(left);
            out[0] = left | (out[0] & leftMask);
            u32 middle = (a >> (32 - shift)) | (b << shift);
            u32 middleMask = mask(middle);
            out[8] = middle | (out[8] & middleMask);
            src += step;
        }
    }
}
