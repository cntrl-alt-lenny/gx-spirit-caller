#include "ov004_wifi.h"

extern char data_ov004_0220ae54[];

extern void func_02087174(void);
extern void func_02089330(void *p, char *base);
extern int func_0208a4fc(int arg);
extern void func_02087de0(int *p);

void func_ov004_021f89dc(void)
{
    u32 size;

    data_ov004_022939d4 = func_ov004_021ff740(0x9c, 4);
    data_ov004_022939d4->data = func_ov004_021fdb14(data_ov004_0220ae54, &size, 0x20);
    func_02087174();
    func_02089330(data_ov004_022939d4, data_ov004_022939d4->data);
    func_0208a4fc(0);
    func_02087de0((int *)&data_ov004_022939d4->handle);
    data_ov004_022939d4->task = func_ov004_02200900(0, func_ov004_021f8918, 0, 0xc8);
}
