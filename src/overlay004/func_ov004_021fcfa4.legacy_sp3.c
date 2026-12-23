#include "ov004_wifi.h"

int func_ov004_021fcfa4(WMStartParentCallback *callback) {
    int index = func_ov004_021fabf0(callback->macAddress);

    if (index == 0) {
        return 0;
    }
    data_ov004_02293c6c->children[index - 1] = func_ov004_021facb0(index);
    return 1;
}
