/* func_ov004_021f2488: open the manual connection settings screen. Allocates
 * its work area, loads the graphics, shows the title, the scroll bar and the
 * text canvas, creates the sprites (with a logo when the connection was set up
 * automatically) and adds the tasks that run the screen. */

#include "ov004_wifi.h"

typedef UiCanvas UiCanvas;

extern const signed char data_ov004_02209388[];
extern const u8 data_ov004_022093dc[][3];
extern u8 data_ov004_02293968;

void func_ov004_021f2488(void) {
    WifiProfile *settings = func_ov004_021f88a0();
    int i;

    data_ov004_02293974 = func_ov004_021ff71c(sizeof(AddressScreen), 4);
    data_ov004_02293974->autoDns = settings->autoDns;
    data_ov004_02293974->lastButton = 12;

    func_ov004_021f2218();
    func_ov004_021f2270();
    if (data_ov004_02293968 == 0) {
        func_ov004_021e3620(0x30, data_ov004_02209388[func_ov004_021e76bc()], settings->slot + 1);
    } else {
        func_ov004_021e3620(0x45, -1, 0);
    }
    func_ov004_021e38ac(1);
    func_ov004_021e3c14();
    func_ov004_021f76f4(2, 0x55, 0xf1, 0x41, data_ov004_02293970 * 55 / 145);

    data_ov004_02293974->canvas = func_ov004_021fef2c(0, 1);
    for (i = 0; i < 7; i++) {
        data_ov004_02293974->frames[i] = func_ov004_021fe590(0, data_ov004_022093dc[0][1]);
    }

    switch (settings->data.status) {
    case 1:
        data_ov004_02293974->logo = func_ov004_021fe590(0, 0x50);
        data_ov004_02293974->logo->priority = 3;
        break;
    case 2:
        data_ov004_02293974->logo = func_ov004_021fe590(0, 0x51);
        data_ov004_02293974->logo->priority = 3;
        break;
    }

    data_ov004_02293974->listTask = func_ov004_02200900(1, func_ov004_021f06e4, 0, 110);
    data_ov004_02293974->task = func_ov004_02200900(0, func_ov004_021f0118, 0, 120);
    func_ov004_021f14c8();
    func_ov004_021f05fc();
    func_ov004_021e7744(func_ov004_021f21bc);
}
