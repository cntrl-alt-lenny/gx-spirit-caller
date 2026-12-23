#include "ov004_wifi.h"

typedef struct {
    int ids[2];
} Messages;

extern const Messages data_ov004_022092ec;

void func_ov004_021ee3c8(void) {
    Messages messages = data_ov004_022092ec;
    int index;

    if (func_ov004_021e5950() != 0) {
        return;
    }
    if (data_ov004_02293958->outcome == 0) {
        func_ov004_021e7744(func_ov004_021ee2c4);
        return;
    }
    if (data_ov004_02293958->outcome == 2) {
        func_ov004_021fa638(6, 3, 1, -1, 0);
        func_ov004_021e7744(func_ov004_021ede4c);
        return;
    }
    func_ov004_021e76cc(0, &index);
    func_ov004_021fa638(messages.ids[index], 2, 1, -1, 0);
    func_ov004_021e7744(func_ov004_021ee0d0);
}
