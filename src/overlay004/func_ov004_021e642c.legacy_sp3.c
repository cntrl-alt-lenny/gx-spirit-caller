typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr;
    u16 attr2;
} Sprite;

typedef struct {
    void *labels[4];
    Sprite *digits[10];
    Sprite *keys[2];
    void *buttons[2];
} Keypad;

extern const u8 data_ov004_022092d0[];
extern const u8 data_ov004_022092dc[];
extern Keypad *data_ov004_02293b20;
extern void func_ov004_021fe330(void *, int, int, int);

static inline void setColor(Sprite *sprite, int state) {
    sprite->attr &= ~0xc00;
    sprite->attr2 = (sprite->attr2 & ~0xf000) | (data_ov004_022092dc[state] << 12);
}

void func_ov004_021e642c(int index, int state) {
    if (index < 0) {
        return;
    }
    if (index < 10) {
        setColor(data_ov004_02293b20->digits[index], state);
    } else if (index - 10 < 2) {
        setColor(data_ov004_02293b20->keys[index - 10], state);
    } else {
        func_ov004_021fe330(data_ov004_02293b20->buttons[index - 12], -1, 0, data_ov004_022092d0[state]);
    }
}
