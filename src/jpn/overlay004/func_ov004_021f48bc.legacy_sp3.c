#include "ov004_wifi.h"

extern const s8 data_ov004_0220949c[];

/* Acts on what was chosen on the list of connections. */
void func_ov004_021f48bc(void) {
    switch (func_ov004_021e349c()) {
    case 0:
        switch (func_ov004_021e76a4()) {
        case 0:
            func_ov004_021f8988(7);
            data_ov004_02293994->outcome = 2;
            break;
        case 1:
            func_ov004_021e340c();
            func_ov004_021e7744(func_ov004_021e8484);
            return;
        }
        break;
    case 1:
        data_ov004_02293994->outcome = 1;
        if (data_ov004_02293990 >= SLOT_CURSOR_ERASE) {
            int slot = data_ov004_02293990 - SLOT_CURSOR_ERASE;

            if (func_ov004_021f8448(slot) == PROFILE_EMPTY) {
                func_ov004_021f8988(9);
                func_ov004_021e3468(-1);
                return;
            }
            func_ov004_021f8988(6);
            func_ov004_021fa638(0x46, 0, 1, data_ov004_0220949c[func_ov004_021e76bc()], slot + 1);
            func_ov004_021f42e0();
            func_ov004_021e340c();
            func_ov004_021e7744(func_ov004_021f4168);
            return;
        }
        if (data_ov004_02293990 <= 2) {
            func_ov004_021f8360(data_ov004_02293990);
        }
        func_ov004_021f8988(6);
        func_ov004_021f4054();
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021f4878);
}
