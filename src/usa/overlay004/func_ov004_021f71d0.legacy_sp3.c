#include "ov004_wifi.h"

int func_ov004_021f71d0(int part) {
    UiRect rect;
    int i;

    for (i = 2; i <= 3; i++) {
        func_ov004_021f70f0(i, &rect);
        if (func_ov004_021ffa5c(&rect)) {
            return i;
        }
    }
    return 0;
}
