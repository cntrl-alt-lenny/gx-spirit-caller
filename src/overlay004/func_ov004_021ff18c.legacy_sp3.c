/* func_ov004_021ff18c: set up the text canvas that covers BG0 of one 2D engine:
 * allocate its characters, point BG0 at them, fill in the screen map and
 * add the task that uploads the canvas when it is marked dirty. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_G2_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_G2S_BG0CNT (*(volatile u16 *)0x04001008)

typedef struct {
    void *resource;
    u32 unk4;
    u16 unk8;
} Font;

typedef struct CharCanvas {
    u8 *charBase;
    int width;
    int height;
    u32 bpp;
    u32 param;
    void *drawGlyph;
    void (*clear)(struct CharCanvas *canvas, int color);
    void *clearArea;
} CharCanvas;

typedef struct {
    CharCanvas *canvas;
    Font *font;
    int hSpace;
    int vSpace;
} TextCanvas;

typedef struct {
    CharCanvas canvas;
    TextCanvas text;
    void *chars;
    void *task;
} BgText;

typedef struct {
    Font fonts[2];
    u8 objText[0x700];
    BgText bgText[2];
    void *objPool;
    void *fontFiles[2];
    u8 dirty[2];
} TextWork;

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const u16 data_ov004_02209a44[];
extern const BgSize data_ov004_02209a48[];
extern const u16 data_ov004_02209a4a[][2];
extern TextWork *data_ov004_02293c84;

extern void func_02080670(u16 *base, int w, int h, int x0, int y0, int n, int idx, int pal);
extern void func_020807b8(CharCanvas *canvas, void *chars, int w, int h, int bpp);
extern void *func_0208e200(void);
extern void *func_0208e220(void);
extern void func_ov004_021fee74(BgText *text, int color);
extern void func_ov004_021ff0b4(int unused, u8 *dirty);
extern void *func_ov004_021ff9a0(u32 size, int align);
extern void *func_ov004_02200b60(int list, void (*func)(int, u8 *), u8 *arg, int priority);

static inline void initTextCanvas(TextCanvas *text, CharCanvas *canvas, Font *font, int hSpace, int vSpace) {
    text->canvas = canvas;
    text->font = font;
    text->hSpace = hSpace;
    text->vSpace = vSpace;
}

BgText *func_ov004_021ff18c(int engine, int font) {
    BgText *text = &data_ov004_02293c84->bgText[engine];
    int height = data_ov004_02209a4a[engine][0];
    int width = data_ov004_02209a48[engine].width;

    text->chars = func_ov004_021ff9a0(width * height * 32, 0x20);
    if (engine == 1) {
        REG_G2S_BG0CNT &= ~0x40;
        REG_G2S_BG0CNT = (REG_G2S_BG0CNT & 0x43) | 0xc00;
    } else {
        REG_G2_BG0CNT &= ~0x40;
        REG_G2_BG0CNT = (REG_G2_BG0CNT & 0x43) | 0xc00;
    }
    func_020807b8(&text->canvas, text->chars, width, height, 4);
    initTextCanvas(&text->text, &text->canvas, &data_ov004_02293c84->fonts[font], 1, 1);
    func_02080670(engine == 1 ? func_0208e200() : func_0208e220(), width, height, 0, 0, 0x20,
                  data_ov004_02209a44[engine], 0xf);
    func_ov004_021fee74(text, 0);
    text->task = func_ov004_02200b60(1, func_ov004_021ff0b4, &data_ov004_02293c84->dirty[engine], 200);
    return text;
}
