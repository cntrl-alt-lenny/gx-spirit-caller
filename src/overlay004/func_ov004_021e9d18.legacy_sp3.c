#include "ov004_wifi.h"

extern u8 data_ov004_02293b6c;
extern u8 data_ov004_02293b70;
extern void *data_ov004_02293b74;
extern Sprite *data_ov004_02293b78;
extern void func_ov004_021e8f50(void);
extern void func_ov004_021e9420(void);
extern void func_ov004_021e9c08(void);
extern void func_ov004_021eafec(void);
extern void func_ov004_02200310(Sprite *);

void func_ov004_021e9d18(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }

    func_ov004_02200310(data_ov004_02293b78);
    func_ov004_021e3bb8();
    func_ov004_021e37f0();
    func_ov004_021fdd38(data_ov004_02293b74);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x14);

    if (data_ov004_02293b70 == 0) {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021e8f50);
        return;
    }
    switch (data_ov004_02293b6c) {
    case 0:
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021e9c08);
        break;
    case 1:
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021e9420);
        break;
    case 2:
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021eafec);
        break;
    }
}
