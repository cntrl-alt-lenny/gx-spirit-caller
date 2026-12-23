typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 rows[8]; } Tile;
extern u16 data_020b4680[];
extern struct { u32 unused, color1, color2, unused2; int mode; } data_02102c7c;

static inline u32 readWord(u32 src) {
    u32 shift = (src & 3) * 8;
    const u32 *p = (const u32 *)(src & ~3);
    return (p[0] >> shift) | (p[1] << (32 - shift));
}
static inline u32 expand(u8 v) {
    u8 high = (v & 0xf0) >> 4;
    u8 low = v & 0xf;
    return data_020b4680[high] | (data_020b4680[low] << 16);
}
static inline u32 mask(u32 v) {
    v |= (v & 0x77777777) + 0x77777777;
    v = 0x77777777 + ((v & 0x88888888) >> 3);
    return v ^ 0x88888888;
}
void func_02002ffc(u32 src, int x, int y, int height, int stride, Tile *dst, int step) {
    u32 color;
    int shift;
    int i;
    if (data_02102c7c.mode != 0) color = data_02102c7c.color1;
    else color = data_02102c7c.color2;
    shift = (x & 7) * 4;
    if (height + (x & 7) >= 16) {
        for (i = 0; i < height; i++) {
            u16 value = readWord(src) & (0xffff >> ((2 - step) * 8));
            u32 a = color * expand(value);
            u32 b = color * expand(value >> 8);
            u32 *row;
            u32 middle;
            b = (b | ((b << 8) | (b << 4))) | (a >> 28) | (a >> 24);
            a = a | ((a << 8) | (a << 4));
            row = &dst[stride * (y >> 3) + (x >> 3)].rows[y & 7];
            y++;
            row[0] = (row[0] & mask(a << shift)) | (a << shift);
            middle = (a >> (32 - shift)) | (b << shift);
            row[8] = (row[8] & mask(middle)) | middle;
            row[16] = (row[16] & mask(b >> (32 - shift))) | (b >> (32 - shift));
            src += step;
        }
    } else {
        for (i = 0; i < height; i++) {
            u16 value = readWord(src) & (0xffff >> ((2 - step) * 8));
            u32 a = color * expand(value);
            u32 b = color * expand(value >> 8);
            u32 *row;
            u32 leftMask;
            u32 middle;
            u32 middleMask;
            b = (b | ((b << 8) | (b << 4))) | (a >> 28) | (a >> 24);
            a = a | ((a << 8) | (a << 4));
            row = &dst[stride * (y >> 3) + (x >> 3)].rows[y & 7];
            y++;
            leftMask = mask(a << shift);
            middle = (a >> (32 - shift)) | (b << shift);
            row[0] = (a << shift) | (row[0] & leftMask);
            middleMask = mask(middle);
            row[8] = middle | (row[8] & middleMask);
            src += step;
        }
    }
}
