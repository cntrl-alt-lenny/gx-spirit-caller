#include "ov004_wifi.h"

extern const u8 data_ov004_022099a4[][DIALOG_BUTTONS];
extern const u8 data_ov004_0220998c[][2];
extern const UiPoint data_ov004_02209a0c[][2];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_02209a0e[][2];

void func_ov004_021fa208(int i)
{
    func_ov004_021fe828(0, data_ov004_022099a4[data_ov004_02293c44->layout][i] + 1,
                        func_ov004_021fe478(data_ov004_02293c44->buttons[i], 0));
    func_ov004_021fe224(data_ov004_02293c44->buttons[i], -1,
                        data_ov004_02209a0c[data_ov004_02293c44->layout][data_ov004_0220998c[data_ov004_02293c44->layout][i]].x,
                        data_ov004_02209a0e[data_ov004_02293c44->layout][data_ov004_0220998c[data_ov004_02293c44->layout][i]][0]);
    func_ov004_021fe1b0(data_ov004_02293c44->buttons[i], -1, 0);
}
