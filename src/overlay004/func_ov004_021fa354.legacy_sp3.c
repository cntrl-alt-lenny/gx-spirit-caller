#include "ov004_wifi.h"

extern const Point data_ov004_02209968;
extern const u8 data_ov004_02209974[];
extern const u8 data_ov004_0220998c[][2];
extern const Point data_ov004_022099dc[];
/* Two labels in one table of sizes: 022099f4 is the width of a layout and
 * 022099f6, read through .x, its height. */
extern const Point data_ov004_022099f4[];
extern const Point data_ov004_022099f6[];
extern const Point data_ov004_02209a0c[][2];
extern void func_ov004_021fa2c8(void *sprite, int y);
extern void func_ov004_021fe224(void *sprite, int index, int x, int y);
extern void func_ov004_021ff544(int left, int top, int right, int bottom, Rect *out);
extern void func_ov004_021ff6d4(int screen, int window, const Rect *rect);

void func_ov004_021fa354(int y) {
    int i;
    int top, bottom;
    Rect rect;

    func_ov004_021fe224(data_ov004_02293c44->panel, -1,
                       data_ov004_022099dc[data_ov004_02293c44->layout].x, y);
    func_ov004_021fe224(data_ov004_02293c44->label, -1,
                       data_ov004_02209968.x + data_ov004_022099dc[data_ov004_02293c44->layout].x,
                       y + data_ov004_02209968.y);
    func_ov004_021fa2c8(data_ov004_02293c44->panel, y);
    func_ov004_021fa2c8(data_ov004_02293c44->label, y);

    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->layout]; i++) {
        func_ov004_021fe224(data_ov004_02293c44->buttons[i], -1,
                           data_ov004_02209a0c[data_ov004_02293c44->layout][data_ov004_0220998c[data_ov004_02293c44->layout][i]].x,
                           y + data_ov004_02209a0c[data_ov004_02293c44->layout][data_ov004_0220998c[data_ov004_02293c44->layout][i]].y - data_ov004_022099dc[data_ov004_02293c44->layout].y);
        func_ov004_021fa2c8(data_ov004_02293c44->buttons[i], y);
    }

    top = y & 0xff;
    if (top >= 192) {
        top = bottom = 0;
    } else {
        bottom = top + data_ov004_022099f6[data_ov004_02293c44->layout].x;
    }
    if (bottom > 192) {
        bottom = 192;
    }
    func_ov004_021ff544(data_ov004_022099dc[data_ov004_02293c44->layout].x, top,
                       data_ov004_022099dc[data_ov004_02293c44->layout].x +
                       data_ov004_022099f4[data_ov004_02293c44->layout].x, bottom, &rect);
    func_ov004_021ff6d4(0, 0, &rect);
}
