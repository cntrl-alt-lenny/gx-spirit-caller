#include "ov004_wifi.h"

extern AossParams *data_ov004_02293b28;
extern unsigned char data_ov004_02293b24;

extern int func_ov004_021de638(void);

void func_ov004_021e7718(int save)
{
    func_ov004_021de638();
    if (save != 0 && data_ov004_02293b28->result == 0 && data_ov004_02293b24 == 1) {
        func_ov004_021f82a8(&data_ov004_02293b28->settings);
    }
    func_ov004_021ff92c(&data_ov004_02293b28);
}
