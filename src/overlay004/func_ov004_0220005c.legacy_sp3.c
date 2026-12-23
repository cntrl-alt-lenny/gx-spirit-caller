#include "ov004_wifi.h"

extern void func_0209a000(void);
extern void func_02099c38(int mask);
extern unsigned int func_02099c24(unsigned int arg);
extern int data_ov004_02293c94;

void func_ov004_0220005c(void) {
    do {
        func_0209a000();
        func_02099c38(4);
    } while (func_02099c24(4));
    func_ov004_021ff92c((void **)&data_ov004_02293c94);
}
