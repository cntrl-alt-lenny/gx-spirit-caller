/* func_ov004_021fef2c: set up the text canvas that covers BG0 of one 2D engine:
 * allocate its characters, point BG0 at them, fill in the screen map and
 * add the task that uploads the canvas when it is marked dirty. */

#include "ov004_wifi.h"
#include <nitro/g2.h>

#define REG_G2_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_G2S_BG0CNT (*(volatile u16 *)0x04001008)

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const u16 data_ov004_022097e4[];
/* Two labels in one table of sizes: 022097e8 is the width of an engine's
 * canvas and 022097ea its height. */
extern const BgSize data_ov004_022097e8[];
extern const u16 data_ov004_022097ea[][2];

extern void NNS_G2dMapScrToCharText(u16 *base, int w, int h, int x0, int y0, int n, int idx, int pal);
extern void NNS_G2dCharCanvasInitForBG(CharCanvas *canvas, void *chars, int w, int h, int bpp);

static inline void initTextCanvas(TextCanvas *text, CharCanvas *canvas, Font *font, int hSpace, int vSpace) {
    text->canvas = canvas;
    text->font = font;
    text->hSpace = hSpace;
    text->vSpace = vSpace;
}

UiCanvas *func_ov004_021fef2c(int engine, int font) {
    UiCanvas *text = &data_ov004_02293a24->canvases[engine];
    int height = data_ov004_022097ea[engine][0];
    int width = data_ov004_022097e8[engine].width;

    text->chars = func_ov004_021ff740(width * height * 32, 0x20);
    if (engine == 1) {
        REG_G2S_BG0CNT &= ~0x40;
        REG_G2S_BG0CNT = (REG_G2S_BG0CNT & 0x43) | 0xc00;
    } else {
        REG_G2_BG0CNT &= ~0x40;
        REG_G2_BG0CNT = (REG_G2_BG0CNT & 0x43) | 0xc00;
    }
    NNS_G2dCharCanvasInitForBG(&text->canvas, text->chars, width, height, 4);
    initTextCanvas(&text->text, &text->canvas, &data_ov004_02293a24->fonts[font], 1, 1);
    NNS_G2dMapScrToCharText(engine == 1 ? G2S_GetBG0ScrPtr() : G2_GetBG0ScrPtr(), width, height, 0, 0, 0x20,
                  data_ov004_022097e4[engine], 0xf);
    func_ov004_021fec14(text, 0);
    text->task = func_ov004_02200900(1, func_ov004_021fee54, &data_ov004_02293a24->dirty[engine], 200);
    return text;
}
