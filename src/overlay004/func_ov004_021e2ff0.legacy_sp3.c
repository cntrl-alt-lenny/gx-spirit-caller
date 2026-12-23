#include "ov004_wifi.h"

struct Data_02293ac4 {
    void *unk0;
    void *unk4;
};

extern struct Data_02293ac4 *data_ov004_02293ac4;

void func_ov004_021e2ff0(void)
{
    func_ov004_02200aa0(1, data_ov004_02293ac4->unk0);
    func_ov004_02200310(data_ov004_02293ac4->unk4);
    func_ov004_021ff92c(&data_ov004_02293ac4);
}
