#include "ov004_wifi.h"

void func_ov004_021f70b4(int value) {
    func_ov004_021fdfc4(data_ov004_022939c8->thumb, -1,
                        data_ov004_022939c8->corner.x,
                        value + data_ov004_022939c8->corner.y);
    data_ov004_022939c8->position = value;
}
