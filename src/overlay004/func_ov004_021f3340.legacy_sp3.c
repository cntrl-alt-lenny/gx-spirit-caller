#include "ov004_wifi.h"

extern int func_ov004_021f3538(void);

void func_ov004_021f3340(void) {
    if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021f3538()) {
        func_ov004_021e3690(0);
    }
}
