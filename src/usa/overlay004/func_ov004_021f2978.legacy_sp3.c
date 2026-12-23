/* func_ov004_021f2978: react to the connection state: either schedule the
 * next screen, or show the error message and schedule its handler. */

#include "ov004_wifi.h"

extern u8 data_ov004_02293978;

void func_ov004_021f2978(void) {
    switch (func_ov004_021e82ac()) {
    case 2:
        data_ov004_02293978 = 1;
        func_ov004_021e7744(func_ov004_021f2b6c);
        break;
    case 4:
        data_ov004_02293978 = 0;
        func_ov004_021f8924();
        func_ov004_021f8988(9);
        func_ov004_021fa638(0xd, 1, 1, -1, 0);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f2940);
        break;
    }
}
