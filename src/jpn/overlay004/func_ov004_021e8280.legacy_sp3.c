#include "ov004_wifi.h"

extern int func_ov004_021def1c(WarpSettings *settings);

void func_ov004_021e8280(void)
{
    WarpSettings settings;

    if (func_ov004_021def1c(&settings) != 1) {
        func_02093b08();
    }
    func_ov004_021f8160(&settings);
}
