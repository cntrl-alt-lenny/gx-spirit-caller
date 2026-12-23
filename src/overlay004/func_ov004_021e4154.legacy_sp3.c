#include "ov004_wifi.h"

void func_ov004_021e4154(UiTask *task, void *arg) {
    int i;
    int j;

    func_ov004_02200aac(0, task);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            func_ov004_021ff314(data_ov004_02293b1c->canvases[i][j]);
            if (i == 0) {
                func_ov004_021fe484(data_ov004_02293b1c->rows[j]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov004_021fe484(data_ov004_02293b1c->buttons[i]);
    }
    for (i = 0; i < 4; i++) {
        func_ov004_02200310(data_ov004_02293b1c->functionKeys[i]);
    }
    for (i = 0; i < 47; i++) {
        func_ov004_02200310(data_ov004_02293b1c->keys[i]);
    }
    func_ov004_021ff92c(&data_ov004_02293b1c);
}
