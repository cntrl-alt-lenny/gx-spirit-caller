/* func_ov004_021fa580: pick the dialog button under the stylus or bound to a
 * key, then activate it. */

#include "ov004_wifi.h"

extern const u8 data_ov004_02209974[];
extern const u8 data_ov004_0220998c[][2];
/* Two labels in one table of byte pairs: 02209998 is the button for key 1 and
 * 02209999 the one for key 2. */
extern s8 data_ov004_02209998[][2];
extern s8 data_ov004_02209999[][2];
extern const Point data_ov004_022099b0[];
extern const Point data_ov004_02209a0c[][2];

extern void func_ov004_021fa208(int index);

void func_ov004_021fa580(void) {
    Rect rect;
    int i;

    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->layout]; i++) {
        func_ov004_021ff510(
            &data_ov004_02209a0c[data_ov004_02293c44->layout]
                                [data_ov004_0220998c[data_ov004_02293c44->layout][i]],
            &data_ov004_022099b0[data_ov004_02293c44->layout], &rect);
        if (func_ov004_021ffc50(&rect)) {
            data_ov004_02293c44->selected = i;
            break;
        }
    }

    if (func_ov004_021ffd70(1)) {
        data_ov004_02293c44->selected =
            data_ov004_02209998[data_ov004_02293c44->layout][0];
    }
    if (func_ov004_021ffd70(2)) {
        data_ov004_02293c44->selected =
            data_ov004_02209999[data_ov004_02293c44->layout][0];
    }

    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->layout]; i++) {
        if (i == data_ov004_02293c44->selected) {
            func_ov004_021fa208(i);
            return;
        }
    }
    data_ov004_02293c44->selected = -1;
}
