typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    Point position;
    Point size;
} LabelRect;

typedef struct {
    u32 attr;
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct {
    void *labels[4];
    Sprite *digits[10];
    Sprite *keys[2];
    void *buttons[2];
    void *rows[4];
    void *cursor;
    void *task;
    u8 action;
    signed char selected;
    u8 unused62;
    u8 page;
    u8 unused64;
    u8 holdFrames;
    u8 key10Enabled;
    u8 digitsEnabled;
    u8 key11Enabled;
} Keypad;

extern const u8 data_ov004_022092d4[];
extern const u8 data_ov004_022092d8[];
extern const Point data_ov004_022092e8;
extern const Point data_ov004_022092ec;
extern const LabelRect data_ov004_02209310;
extern const u16 data_ov004_02209334[];
extern Keypad *data_ov004_02293b20;

extern void func_ov004_021e6508(int, int);
extern void func_ov004_021e71bc(void *);
extern void func_ov004_021fe1b0(void *, int, int);
extern void func_ov004_021fe3b8(void *, int, int, int);
extern void *func_ov004_021fe510(int, int, int);
extern void *func_ov004_021fe7a8(int, int, int);
extern Sprite *func_ov004_021fe7f0(int, int);
extern void func_ov004_021fee8c(void *, int, int, int, int, int, int, const u16 *);
extern void *func_ov004_021ff340(int, int, int, int, int *, int);
extern void *func_ov004_021ff97c(unsigned int, int);
extern void *func_ov004_02200b60(int, void (*)(void *), void *, unsigned int);

static inline void hideSprite(Sprite *sprite) {
    sprite->attr = (sprite->attr & 0xc1fffcff) | 0x200;
}

void func_ov004_021e7300(void) {
    int i;
    int index;
    int j;
    LabelRect rect = data_ov004_02209310;
    int tile;
    u16 text[2];

    rect.size = data_ov004_022092e8;
    data_ov004_02293b20 = func_ov004_021ff97c(sizeof(Keypad), 4);
    data_ov004_02293b20->action = 0x1f;
    data_ov004_02293b20->page = 0;
    data_ov004_02293b20->key10Enabled = 1;
    data_ov004_02293b20->digitsEnabled = 1;
    data_ov004_02293b20->key11Enabled = 1;

    for (i = 0; i < 10; i++) {
        data_ov004_02293b20->digits[i] = func_ov004_021fe7f0(0, 0x36);
        hideSprite(data_ov004_02293b20->digits[i]);
        data_ov004_02293b20->digits[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        data_ov004_02293b20->keys[i] = func_ov004_021fe7f0(0, data_ov004_022092d4[i]);
        hideSprite(data_ov004_02293b20->keys[i]);
        data_ov004_02293b20->keys[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        data_ov004_02293b20->buttons[i] = func_ov004_021fe7a8(0, data_ov004_022092d8[i], 1);
        func_ov004_021fe3b8(data_ov004_02293b20->buttons[i], -1, 0x200, 0);
        func_ov004_021fe1b0(data_ov004_02293b20->buttons[i], -1, 3);
    }

    text[1] = 0;
    for (i = 0; i < 4; i++) {
        data_ov004_02293b20->labels[i] = func_ov004_021ff340(
            0, data_ov004_022092ec.x, data_ov004_022092ec.y, 0, &tile, 0);
        index = i * 3;
        rect.position.x = 0;
        for (j = 0; j < 3; j++, index++, rect.position.x += 0x20) {
            text[0] = data_ov004_02209334[index];
            func_ov004_021fee8c(data_ov004_02293b20->labels[i], rect.position.x, rect.position.y,
                                rect.size.x, rect.size.y, 2, 0x480, text);
        }
        data_ov004_02293b20->rows[i] = func_ov004_021fe510(0, tile, 0);
    }

    data_ov004_02293b20->cursor = func_ov004_021fe7a8(0, 0x44, 1);
    func_ov004_021fe3b8(data_ov004_02293b20->cursor, -1, 0x200, 0);
    func_ov004_021fe1b0(data_ov004_02293b20->cursor, -1, 2);
    data_ov004_02293b20->task = func_ov004_02200b60(0, func_ov004_021e71bc, 0, 0x78);
    func_ov004_021e6508(0, 0xc0);
}
