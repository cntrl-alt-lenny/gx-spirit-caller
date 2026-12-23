#include "ov004_wifi.h"

int func_ov004_021fcd44(WMStartParentCallback *callback) {
    int index = func_ov004_021fa990(callback->macAddress);

    if (index == 0) {
        return 0;
    }
    data_ov004_02293a0c->children[index - 1] = func_ov004_021faa50(index);
    return 1;
}
