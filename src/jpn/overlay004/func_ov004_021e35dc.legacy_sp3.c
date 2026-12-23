#include "ov004_wifi.h"

extern unsigned char data_ov004_0229386c;

int func_ov004_021e35dc(void) {
    if (data_ov004_0229386c == 0) {
        return 0;
    }
    func_ov004_021fed98(1);
    data_ov004_0229386c = 0;
    return 1;
}
