#include "ov004_wifi.h"

extern const u8 data_ov004_02209974[];

void func_ov004_021fa020(UiTask *task, void *arg)
{
    int i;

    *(volatile u32 *)0x4000000 &= ~0xe000;
    func_ov004_021fe484(data_ov004_02293c44->panel);
    func_ov004_021fe484(data_ov004_02293c44->label);
    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->layout]; i++) {
        if (data_ov004_02293c44->buttons[i]) {
            func_ov004_021fe484(data_ov004_02293c44->buttons[i]);
        }
    }
    func_ov004_021ff314(data_ov004_02293c44->unk_10);
    func_ov004_02200aac(1, task);
    func_ov004_021ff92c(&data_ov004_02293c44);
}
