#include "ov004_wifi.h"

void func_ov004_021f7314(int value) {
    func_ov004_021fe224(data_ov004_02293c28->thumb, -1,
                        data_ov004_02293c28->corner.x,
                        value + data_ov004_02293c28->corner.y);
    data_ov004_02293c28->position = value;
}
