#include "ov004_wifi.h"

void func_ov004_021e3f40(UiTask *task, void *arg) {
    int i;
    int j;

    func_ov004_0220084c(0, task);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            func_ov004_021ff0b4(data_ov004_022938bc->canvases[i][j]);
            if (i == 0) {
                func_ov004_021fe224(data_ov004_022938bc->rows[j]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov004_021fe224(data_ov004_022938bc->buttons[i]);
    }
    for (i = 0; i < 4; i++) {
        func_ov004_022000b0(data_ov004_022938bc->functionKeys[i]);
    }
    for (i = 0; i < 47; i++) {
        func_ov004_022000b0(data_ov004_022938bc->keys[i]);
    }
    func_ov004_021ff6cc(&data_ov004_022938bc);
}
