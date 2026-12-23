/* func_ov004_021f0e64: move the sprites of the manual connection settings
 * screen to match the scroll position. The five row sprites follow the list,
 * the logo shows only while the first line is visible, and the two sprites
 * for lines 2 and 6 are moved off screen when their line is scrolled away. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr01;
    u16 charNo : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct BgText BgText;

typedef struct {
    void *timerTask;
    u8 timers[4];
    void *files[3];
    BgText *text;
    Sprite *sprites[7];
    Sprite *logo;
    void *unk_38;
    void *scrollTask;
    u8 unk_40[2];
    u8 unk_42;
    u8 autoDns;
    u8 scrolled;
} ScreenWork;

extern u16 data_ov004_02293bd0;
extern ScreenWork *data_ov004_02293bd4;

extern int func_0208bd88(int numer, int denom);
extern int func_0208bde0(int numer, int denom);

static inline void SetSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void GetSpritePosition(const Sprite *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021f0e64(void) {
    int line = func_0208bde0(data_ov004_02293bd0, 29);
    int top = 0x34 - func_0208bd88(data_ov004_02293bd0, 29);
    int rowY;
    int i;
    int x;
    int y;

    if (data_ov004_02293bd4->logo != 0) {
        if (line == 0) {
            x = 0x26;
        } else {
            x = 0x100;
        }
        SetSpritePosition(data_ov004_02293bd4->logo, x, top);
    }

    rowY = top;
    for (i = 0; i < 5; i++) {
        GetSpritePosition(data_ov004_02293bd4->sprites[i], (u32 *)&x, (u32 *)&y);
        SetSpritePosition(data_ov004_02293bd4->sprites[i], x, rowY);
        rowY += 29;
    }

    if (line <= 2) {
        GetSpritePosition(data_ov004_02293bd4->sprites[5], (u32 *)&x, (u32 *)&y);
        SetSpritePosition(data_ov004_02293bd4->sprites[5], x, top + (2 - line) * 29);
    } else {
        SetSpritePosition(data_ov004_02293bd4->sprites[5], 0x100, 0);
    }

    if (line >= 2 && line <= 6) {
        GetSpritePosition(data_ov004_02293bd4->sprites[6], (u32 *)&x, (u32 *)&y);
        SetSpritePosition(data_ov004_02293bd4->sprites[6], x, top + (6 - line) * 29);
    } else {
        SetSpritePosition(data_ov004_02293bd4->sprites[6], 0x100, 0);
    }

    data_ov004_02293bd4->scrolled = 1;
}
