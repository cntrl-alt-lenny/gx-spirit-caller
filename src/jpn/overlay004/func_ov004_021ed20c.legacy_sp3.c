#include "ov004_wifi.h"

extern u8 data_ov004_0229394c;
extern u16 data_ov004_02293950;

void func_ov004_021ed20c(void) {
    int index;

    if (data_ov004_02293954->scrollTask != 0) {
        return;
    }
    if (data_ov004_02293954->disabled != 0) {
        return;
    }
    switch (func_ov004_021e349c()) {
    case 0:
        func_ov004_021f8988(7);
        break;
    case 1:
        if (data_ov004_0229394c == 4) {
            data_ov004_02293954->confirmed = 1;
            func_ov004_021f8988(6);
            func_ov004_021ec6bc();
        } else {
            index = data_ov004_0229394c + func_0208bcf8(data_ov004_02293950, 0x1c);
            if (data_ov004_02293954->networks[index].security == 2) {
                func_ov004_021f8988(9);
                func_ov004_021f7650();
                func_ov004_021e340c();
                func_ov004_021fa638(14, 1, 1, -1, 0);
                func_ov004_021e7744(func_ov004_021ec684);
                return;
            }
            data_ov004_02293954->confirmed = 1;
            data_ov004_02293954->selected = index;
            func_ov004_021f8988(6);
        }
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021ed1e4);
}
