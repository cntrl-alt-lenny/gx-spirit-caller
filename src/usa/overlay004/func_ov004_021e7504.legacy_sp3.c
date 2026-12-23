#include "ov004_wifi.h"

extern AossParams *data_ov004_022938c8;
extern unsigned char data_ov004_022938c4;

extern int func_ov004_021de424(void);

void func_ov004_021e7504(int save)
{
    func_ov004_021de424();
    if (save != 0 && data_ov004_022938c8->result == 0 && data_ov004_022938c4 == 1) {
        func_ov004_021f8048(&data_ov004_022938c8->settings);
    }
    func_ov004_021ff6cc(&data_ov004_022938c8);
}
