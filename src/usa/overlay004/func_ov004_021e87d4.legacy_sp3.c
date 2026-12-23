#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_022091a8[];
extern const UiRectColumn data_ov004_022091aa[];
extern const UiRectColumn data_ov004_022091ac[];
extern const UiRectColumn data_ov004_022091ae[];
extern u8 data_ov004_02293900;

void func_ov004_021e87d4(int mode) {
    if (mode == 1) {
        return;
    }
    if (mode == 3) {
        return;
    }
    data_ov004_02293900 ^= 1;
    func_ov004_021f8988(8);
    func_ov004_021e39e4(data_ov004_022091a8[data_ov004_02293900][0],
                        data_ov004_022091ac[data_ov004_02293900][0],
                        data_ov004_022091aa[data_ov004_02293900][0],
                        data_ov004_022091ae[data_ov004_02293900][0]);
}
