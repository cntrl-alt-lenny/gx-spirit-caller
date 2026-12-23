#include "ov004_wifi.h"

int func_ov004_021f7430(int part) {
    UiRect rect;
    int i;

    for (i = 2; i <= 3; i++) {
        func_ov004_021f7350(i, &rect);
        if (func_ov004_021ffcbc(&rect)) {
            return i;
        }
    }
    return 0;
}
