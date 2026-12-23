typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u32 attr;
    u16 tile;
    u16 unused;
} Sprite;

typedef struct {
    u32 unk0;
    Sprite *cursor;
    u8 index;
    u8 frame;
} CursorState;

extern CursorState *data_ov004_02293ac4;
extern const u8 data_ov004_02208f60[];
extern const Point data_ov004_02208f64;

extern int func_0208bd88(int numer, int denom);
extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021fe828(int screen, int index, void *dest);

static inline void setMode(Sprite *sprite, int mode, int palette) {
    sprite->attr = (sprite->attr & ~0xc00) | (mode << 10);
    sprite->tile = (sprite->tile & ~0xf000) | (palette << 12);
}

static inline void setPosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e2efc(void) {
    int index;

    data_ov004_02293ac4->frame = func_0208bd88(data_ov004_02293ac4->frame + 1, 0x28);
    index = func_0208bde0(data_ov004_02293ac4->frame, 5) + 0x47;
    func_ov004_021fe828(0, index, data_ov004_02293ac4->cursor);
    data_ov004_02293ac4->cursor->tile = (data_ov004_02293ac4->cursor->tile & ~0xc00) | 0x400;
    setMode(data_ov004_02293ac4->cursor, 0, data_ov004_02208f60[data_ov004_02293ac4->index]);
    setPosition(data_ov004_02293ac4->cursor, data_ov004_02208f64.x, data_ov004_02208f64.y);
}
