#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_022091a8[];
extern const UiRectColumn data_ov004_022091aa[];
extern const UiRectColumn data_ov004_022091ac[];
extern const UiRectColumn data_ov004_022091ae[];
extern u8 data_ov004_02293900;

void func_ov004_021e8d3c(void) {
    func_ov004_021e8c48();
    func_ov004_021e3c54(0);
    func_ov004_021e3620(0x2e, -1, 0);
    func_ov004_021f8ac0(4);
    func_ov004_021e39e4(data_ov004_022091a8[data_ov004_02293900][0],
                        data_ov004_022091ac[data_ov004_02293900][0],
                        data_ov004_022091aa[data_ov004_02293900][0],
                        data_ov004_022091ae[data_ov004_02293900][0]);
    func_ov004_021e7744(func_ov004_021e8bec);
}
