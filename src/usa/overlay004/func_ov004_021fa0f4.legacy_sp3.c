#include "ov004_wifi.h"

extern const UiPoint data_ov004_02209708;
extern const u8 data_ov004_02209714[];
extern const u8 data_ov004_0220972c[][2];
extern const UiPoint data_ov004_0220977c[];
/* Two labels in one table of sizes: 02209794 is the width of a layout and
 * 02209796, read through .x, its height. */
extern const UiPoint data_ov004_02209794[];
extern const UiPoint data_ov004_02209796[];
extern const UiPoint data_ov004_022097ac[][2];

void func_ov004_021fa0f4(int y) {
    int i;
    int top, bottom;
    UiRect rect;

    func_ov004_021fdfc4(data_ov004_022939e4->panel, -1,
                       data_ov004_0220977c[data_ov004_022939e4->layout].x, y);
    func_ov004_021fdfc4(data_ov004_022939e4->label, -1,
                       data_ov004_02209708.x + data_ov004_0220977c[data_ov004_022939e4->layout].x,
                       y + data_ov004_02209708.y);
    func_ov004_021fa068(data_ov004_022939e4->panel, y);
    func_ov004_021fa068(data_ov004_022939e4->label, y);

    for (i = 0; i < data_ov004_02209714[data_ov004_022939e4->layout]; i++) {
        func_ov004_021fdfc4(data_ov004_022939e4->buttons[i], -1,
                           data_ov004_022097ac[data_ov004_022939e4->layout][data_ov004_0220972c[data_ov004_022939e4->layout][i]].x,
                           y + data_ov004_022097ac[data_ov004_022939e4->layout][data_ov004_0220972c[data_ov004_022939e4->layout][i]].y - data_ov004_0220977c[data_ov004_022939e4->layout].y);
        func_ov004_021fa068(data_ov004_022939e4->buttons[i], y);
    }

    top = y & 0xff;
    if (top >= 192) {
        top = bottom = 0;
    } else {
        bottom = top + data_ov004_02209796[data_ov004_022939e4->layout].x;
    }
    if (bottom > 192) {
        bottom = 192;
    }
    func_ov004_021ff2e4(data_ov004_0220977c[data_ov004_022939e4->layout].x, top,
                       data_ov004_0220977c[data_ov004_022939e4->layout].x +
                       data_ov004_02209794[data_ov004_022939e4->layout].x, bottom, &rect);
    func_ov004_021ff474(0, 0, &rect);
}
