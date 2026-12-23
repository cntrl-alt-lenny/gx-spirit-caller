#include "ov004_wifi.h"

extern int func_020a3a08(int channel);

void func_ov004_021fb4d8(const GameInfo *a, u16 b) {
    func_ov004_021fabc0(2);
    if (func_020a3a08(b)) {
        func_ov004_021fabc0(7);
        return;
    }
    if (func_ov004_021fb404(a)) {
        return;
    }
    func_02093b08();
}
