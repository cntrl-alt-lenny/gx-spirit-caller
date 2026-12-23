#include "ov004_wifi.h"

extern const u8 data_ov004_02209714[];

void func_ov004_021f9dc0(UiTask *task, void *arg)
{
    int i;

    *(volatile u32 *)0x4000000 &= ~0xe000;
    func_ov004_021fe224(data_ov004_022939e4->panel);
    func_ov004_021fe224(data_ov004_022939e4->label);
    for (i = 0; i < data_ov004_02209714[data_ov004_022939e4->layout]; i++) {
        if (data_ov004_022939e4->buttons[i]) {
            func_ov004_021fe224(data_ov004_022939e4->buttons[i]);
        }
    }
    func_ov004_021ff0b4(data_ov004_022939e4->canvas);
    func_ov004_0220084c(1, task);
    func_ov004_021ff6cc(&data_ov004_022939e4);
}
