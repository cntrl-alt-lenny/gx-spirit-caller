#include "ov004_wifi.h"

extern const u8 data_ov004_02209744[][DIALOG_BUTTONS];
extern const u8 data_ov004_0220972c[][2];
extern const UiPoint data_ov004_022097ac[][2];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_022097ae[][2];

void func_ov004_021f9fa8(int i)
{
    func_ov004_021fe5c8(0, data_ov004_02209744[data_ov004_022939e4->layout][i] + 1,
                        func_ov004_021fe218(data_ov004_022939e4->buttons[i], 0));
    func_ov004_021fdfc4(data_ov004_022939e4->buttons[i], -1,
                        data_ov004_022097ac[data_ov004_022939e4->layout][data_ov004_0220972c[data_ov004_022939e4->layout][i]].x,
                        data_ov004_022097ae[data_ov004_022939e4->layout][data_ov004_0220972c[data_ov004_022939e4->layout][i]][0]);
    func_ov004_021fdf50(data_ov004_022939e4->buttons[i], -1, 0);
}
