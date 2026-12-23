#include "ov004_wifi.h"

extern void func_ov004_021f00d0(void);
extern void func_ov004_021efcf8(void);
extern void func_ov004_021efcbc(void);

void func_ov004_021f016c(void)
{
    func_ov004_021f00d0();
    func_ov004_021efcf8();
    func_ov004_021e7958(func_ov004_021efcbc);
}
