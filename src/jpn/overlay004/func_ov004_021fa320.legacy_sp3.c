/* func_ov004_021fa320: pick the dialog button under the stylus or bound to a
 * key, then activate it. */

#include "ov004_wifi.h"

extern const u8 data_ov004_02209714[];
extern const u8 data_ov004_0220972c[][2];
/* Two labels in one table of byte pairs: 02209738 is the button for key 1 and
 * 02209739 the one for key 2. */
extern s8 data_ov004_02209738[][2];
extern s8 data_ov004_02209739[][2];
extern const UiPoint data_ov004_02209750[];
extern const UiPoint data_ov004_022097ac[][2];

void func_ov004_021fa320(UiTask *task, void *arg) {
    UiRect rect;
    int i;

    for (i = 0; i < data_ov004_02209714[data_ov004_022939e4->layout]; i++) {
        func_ov004_021ff2b0(
            &data_ov004_022097ac[data_ov004_022939e4->layout]
                                [data_ov004_0220972c[data_ov004_022939e4->layout][i]],
            &data_ov004_02209750[data_ov004_022939e4->layout], &rect);
        if (func_ov004_021ff9f0(&rect)) {
            data_ov004_022939e4->selected = i;
            break;
        }
    }

    if (func_ov004_021ffb10(1)) {
        data_ov004_022939e4->selected =
            data_ov004_02209738[data_ov004_022939e4->layout][0];
    }
    if (func_ov004_021ffb10(2)) {
        data_ov004_022939e4->selected =
            data_ov004_02209739[data_ov004_022939e4->layout][0];
    }

    for (i = 0; i < data_ov004_02209714[data_ov004_022939e4->layout]; i++) {
        if (i == data_ov004_022939e4->selected) {
            func_ov004_021f9fa8(i);
            return;
        }
    }
    data_ov004_022939e4->selected = -1;
}
