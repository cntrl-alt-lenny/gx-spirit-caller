#include "ov004_wifi.h"

extern int func_020a3afc(int channel);

void func_ov004_021fb738(const GameInfo *a, u16 b) {
    func_ov004_021fae20(2);
    if (func_020a3afc(b)) {
        func_ov004_021fae20(7);
        return;
    }
    if (func_ov004_021fb664(a)) {
        return;
    }
    func_02093bfc();
}
