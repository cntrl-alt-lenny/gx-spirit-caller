#include "ov004_wifi.h"

extern void func_02099f0c(void);
extern void func_02099b44(int mask);
extern unsigned int func_02099b30(unsigned int arg);

void func_ov004_021ffdfc(void) {
    do {
        func_02099f0c();
        func_02099b44(4);
    } while (func_02099b30(4));
    func_ov004_021ff6cc(&data_ov004_02293a34);
}
