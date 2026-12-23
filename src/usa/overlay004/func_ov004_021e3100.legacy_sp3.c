#include "ov004_wifi.h"

#define BAR_NONE (-1)

extern const u8 data_ov004_02208d10[];                      /* buttons in each layout */
extern const u8 data_ov004_02208d30[][BAR_BUTTONS];         /* place of each button */
extern const u8 data_ov004_02208d20[][BAR_BUTTONS];         /* its cell; the next is it pressed */
extern const UiPoint data_ov004_02208d18[BAR_BUTTONS];      /* corner of each place */
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_02208d1a[BAR_BUTTONS]; /* its y */
extern const UiPoint data_ov004_02208d0c;                   /* size of a button */

/* Looks for a button of the bar touched with the stylus. */
void func_ov004_021e3100(UiTask *task, void *arg) {
    UiRect rect;
    int count = data_ov004_02208d10[data_ov004_02293868->layout];
    int i;

    if (!data_ov004_02293868->locked) {
        if (data_ov004_02293868->result != BAR_NONE) {
            return;
        }
        for (i = 0; i < count; i++) {
            func_ov004_021ff2b0(
                &data_ov004_02208d18[data_ov004_02208d30[data_ov004_02293868->layout][i]],
                &data_ov004_02208d0c, &rect);
            if (func_ov004_021ff9f0(&rect)) {
                int cell;

                if (data_ov004_02293868->task) {
                    break;
                }
                cell = data_ov004_02208d20[data_ov004_02293868->layout][i] + 1;
                func_ov004_021fe5c8(0, cell, func_ov004_021fe218(data_ov004_02293868->buttons[i], 0));
                func_ov004_021fdfc4(
                    data_ov004_02293868->buttons[i], -1,
                    data_ov004_02208d18[data_ov004_02208d30[data_ov004_02293868->layout][i]].x,
                    data_ov004_02208d1a[data_ov004_02208d30[data_ov004_02293868->layout][i]][0]);
                func_ov004_021fdf50(data_ov004_02293868->buttons[i], -1, 1);
                data_ov004_02293868->task = func_ov004_02200900(0, func_ov004_021e2f14, 0, 0x6e);
                data_ov004_02293868->result = i;
                return;
            }
        }
    }
    data_ov004_02293868->result = BAR_NONE;
}
