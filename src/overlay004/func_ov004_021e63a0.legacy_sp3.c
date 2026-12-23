typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr01;
    u32 attr23;
} Sprite;

typedef struct ObjBlock ObjBlock;
typedef struct TextCanvas TextCanvas;

typedef struct {
    TextCanvas *canvas[4];
    Sprite *digits[10];
    Sprite *smallKeys[2];
    ObjBlock *wideKeys[2];
    ObjBlock *texts[4];
    ObjBlock *cursorBlock;
    u8 unk_5c[4];
    u8 pressed;
    s8 touched;
    u8 unk_62;
    s8 cursor;
} NumberPad;

typedef struct {
    u16 value;
    u16 pad;
} KeyCoord;

extern NumberPad *data_ov004_02293b20;
extern KeyCoord data_ov004_02209378[];
extern KeyCoord data_ov004_0220937a[];

extern Sprite *func_ov004_021fe478(ObjBlock *block, int index);
extern void func_ov004_021fe828(int screen, int id, Sprite *sprite);
extern void func_ov004_021fe1b0(ObjBlock *block, int index, int priority);
extern void func_ov004_021fe224(ObjBlock *block, int index, int x, int y);

void func_ov004_021e63a0(void) {
    int id = data_ov004_02293b20->cursor <= 0xb ? 0x44 : 0x45;

    func_ov004_021fe828(0, id, func_ov004_021fe478(data_ov004_02293b20->cursorBlock, 0));
    func_ov004_021fe1b0(data_ov004_02293b20->cursorBlock, -1, 2);
    func_ov004_021fe224(data_ov004_02293b20->cursorBlock, -1,
                        data_ov004_02209378[data_ov004_02293b20->cursor].value,
                        data_ov004_0220937a[data_ov004_02293b20->cursor].value);
}
