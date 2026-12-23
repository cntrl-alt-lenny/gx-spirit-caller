/* func_ov004_021ff18c: set up the text canvas that covers BG0 of one 2D engine:
 * allocate its characters, point BG0 at them, fill in the screen map and
 * add the task that uploads the canvas when it is marked dirty. */

#include "ov004_wifi.h"

#define REG_G2_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_G2S_BG0CNT (*(volatile u16 *)0x04001008)

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const u16 data_ov004_02209a44[];
/* Two labels in one table of sizes: 02209a48 is the width of an engine's
 * canvas and 02209a4a its height. */
extern const BgSize data_ov004_02209a48[];
extern const u16 data_ov004_02209a4a[][2];

extern void func_02080670(u16 *base, int w, int h, int x0, int y0, int n, int idx, int pal);
extern void func_020807b8(CharCanvas *canvas, void *chars, int w, int h, int bpp);
extern void *func_0208e200(void);
extern void *func_0208e220(void);
extern void func_ov004_021fee74(BgText *text, int color);
extern void func_ov004_021ff0b4(void *task, void *arg);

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
