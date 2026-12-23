#include "ov004_wifi.h"

typedef struct {
    int ids[2];
} Messages;

extern const Messages data_ov004_0220954c;

void func_ov004_021ee628(void) {
    Messages messages = data_ov004_0220954c;
    int index;

    if (func_ov004_021e5b64() != 0) {
        return;
    }
    if (data_ov004_02293bb8->outcome == 0) {
        func_ov004_021e7958(func_ov004_021ee524);
        return;
    }
    if (data_ov004_02293bb8->outcome == 2) {
        func_ov004_021fa898(6, 3, 1, -1, 0);
        func_ov004_021e7958(func_ov004_021ee0ac);
        return;
    }
    func_ov004_021e78e0(0, &index);
    func_ov004_021fa898(messages.ids[index], 2, 1, -1, 0);
    func_ov004_021e7958(func_ov004_021ee330);
}
