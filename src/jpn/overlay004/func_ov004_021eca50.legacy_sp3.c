#include "ov004_wifi.h"

extern unsigned short data_ov004_02293950;

void func_ov004_021eca50(UiTask *a, void *arg) {
    int rem;

    func_ov004_021f7650();
    func_ov004_021e39a4();
    data_ov004_02293950 += 4;
    rem = func_0208bca0(data_ov004_02293950, 0x1c);
    if (rem >= 4) {
        func_ov004_021ecbcc();
        return;
    }
    data_ov004_02293950 -= rem;
    func_ov004_021ece90();
    func_ov004_021f7680(func_0208bcf8(data_ov004_02293950 * data_ov004_02293954->count, data_ov004_02293954->maxScroll));
    func_ov004_021f7668();
    func_ov004_021ec984();
    data_ov004_02293954->scrollTask = 0;
    func_ov004_0220084c(0, a);
}
