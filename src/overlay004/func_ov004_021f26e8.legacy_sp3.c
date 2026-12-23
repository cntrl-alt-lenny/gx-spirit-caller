/* func_ov004_021f26e8: open the manual connection settings screen. Allocates
 * its work area, loads the graphics, shows the title, the scroll bar and the
 * text canvas, creates the sprites (with a logo when the connection was set up
 * automatically) and adds the tasks that run the screen. */

#include "ov004_wifi.h"

typedef UiCanvas UiCanvas;

extern const signed char data_ov004_022095e8[];
extern const u8 data_ov004_0220963c[][3];
extern u8 data_ov004_02293bc8;

void func_ov004_021f26e8(void) {
    WifiProfile *settings = func_ov004_021f8b00();
    int i;

    data_ov004_02293bd4 = func_ov004_021ff97c(sizeof(AddressScreen), 4);
    data_ov004_02293bd4->autoDns = settings->autoDns;
    data_ov004_02293bd4->lastButton = 12;

    func_ov004_021f2478();
    func_ov004_021f24d0();
    if (data_ov004_02293bc8 == 0) {
        func_ov004_021e3834(0x30, data_ov004_022095e8[func_ov004_021e78d0()], settings->slot + 1);
    } else {
        func_ov004_021e3834(0x45, -1, 0);
    }
    func_ov004_021e3ac0(1);
    func_ov004_021e3e28();
    func_ov004_021f7954(2, 0x55, 0xf1, 0x41, data_ov004_02293bd0 * 55 / 145);

    data_ov004_02293bd4->canvas = func_ov004_021ff18c(0, 1);
    for (i = 0; i < 7; i++) {
        data_ov004_02293bd4->frames[i] = func_ov004_021fe7f0(0, data_ov004_0220963c[0][1]);
    }

    switch (settings->data.status) {
    case 1:
        data_ov004_02293bd4->logo = func_ov004_021fe7f0(0, 0x50);
        data_ov004_02293bd4->logo->priority = 3;
        break;
    case 2:
        data_ov004_02293bd4->logo = func_ov004_021fe7f0(0, 0x51);
        data_ov004_02293bd4->logo->priority = 3;
        break;
    }

    data_ov004_02293bd4->listTask = func_ov004_02200b60(1, func_ov004_021f0944, 0, 110);
    data_ov004_02293bd4->task = func_ov004_02200b60(0, func_ov004_021f0378, 0, 120);
    func_ov004_021f1728();
    func_ov004_021f085c();
    func_ov004_021e7958(func_ov004_021f241c);
}
