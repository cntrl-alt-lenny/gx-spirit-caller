typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

extern Keyboard *data_ov004_02293b1c;
extern const u8 data_ov004_02209004[];
extern const u8 data_ov004_02209008[];

extern void func_ov004_021fe330(void *, int, int, int);

static inline void setPalette(Sprite *sprite, int palette) {
    sprite->attr &= ~0xc00;
    sprite->tile = (sprite->tile & ~0xf000) | (palette << 12);
}

void func_ov004_021e4a10(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 47) {
        setPalette(data_ov004_02293b1c->keys[index], data_ov004_02209004[state]);
    } else if (index - 47 < 4) {
        setPalette(data_ov004_02293b1c->markers[index - 47], data_ov004_02209004[state]);
    } else {
        func_ov004_021fe330(data_ov004_02293b1c->buttons[index - 51], -1, 0, data_ov004_02209008[state]);
    }
}
