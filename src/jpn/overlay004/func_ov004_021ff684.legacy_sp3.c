#include "ov004_wifi.h"

extern void func_0207d370(char *o, int p);

void func_ov004_021ff684(int p) {
    unsigned int old = func_020904f4(1);
    if (p == 0) {
        return;
    }
    func_0207d370(data_ov004_02293a28, p);
    func_0209053c(old);
}
