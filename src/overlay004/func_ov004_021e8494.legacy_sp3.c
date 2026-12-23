#include "ov004_wifi.h"

extern int func_ov004_021df130(WarpSettings *settings);

void func_ov004_021e8494(void)
{
    WarpSettings settings;

    if (func_ov004_021df130(&settings) != 1) {
        func_02093bfc();
    }
    func_ov004_021f83c0(&settings);
}
