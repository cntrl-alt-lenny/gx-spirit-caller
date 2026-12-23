typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u8 count[5];
} RowCounts;

typedef struct {
    u32 attr;
    u16 tile;
    u16 unused;
} Sprite;

typedef struct {
    void *labels[3][4];
    Sprite *keys[47];
    Sprite *markers[4];
    void *buttons[2];
    void *rows[4];
} Keyboard;

extern const RowCounts data_ov004_0220902c;
extern const RowCounts data_ov004_02209034;
extern const RowCounts data_ov004_02209024;
extern const Point data_ov004_0220906c[];
extern const Point data_ov004_0220904c[];
extern const Point data_ov004_02209044[];
extern Keyboard *data_ov004_02293b1c;

extern void func_ov004_021feddc(void *, int, int, void *, int);
extern int func_0208bd88(int numer, int denom);
extern void func_ov004_021fe3b8(void *, int, int, int);
extern void func_ov004_021fe224(void *, int, int, int);

static inline void showSprite(Sprite *sprite) {
    sprite->attr &= 0xc1fffcff;
}

static inline void setPosition(Sprite *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021e4b78(int page, int row, u16 y) {
    const RowCounts keys = data_ov004_0220902c;
    const RowCounts markers = data_ov004_02209034;
    const RowCounts buttons = data_ov004_02209024;
    int index;
    int marker;
    int i;

    for (i = 0, index = row * 12; i < keys.count[row]; i++, index++) {
        showSprite(data_ov004_02293b1c->keys[index]);
        setPosition(data_ov004_02293b1c->keys[index], data_ov004_0220906c[index].x, y);
    }

    if (row < 4) {
        func_ov004_021feddc(data_ov004_02293b1c->labels[page][row], data_ov004_0220906c[row * 12].x,
                            y, data_ov004_02293b1c->rows[row], 2);
    }

    marker = func_0208bd88(row + 3, 4);
    for (i = 0; i < markers.count[row]; i++) {
        showSprite(data_ov004_02293b1c->markers[marker]);
        setPosition(data_ov004_02293b1c->markers[marker], data_ov004_0220904c[marker].x, y);
    }

    for (i = 0; i < buttons.count[row]; i++) {
        func_ov004_021fe3b8(data_ov004_02293b1c->buttons[i], -1, 0, 0);
        func_ov004_021fe224(data_ov004_02293b1c->buttons[i], -1, data_ov004_02209044[i].x, y);
    }
}
