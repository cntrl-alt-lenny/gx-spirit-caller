#include "ov004_wifi.h"

extern const char data_ov004_0220ad70[];
extern u8 data_ov004_02293bc8;
extern int DWCi_BACKUPlConvMaskCidr(unsigned char *p);

void func_ov004_021f17ec(void) {
    int i;
    u32 selected;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }

    func_ov004_02200aa0(0, data_ov004_02293bd4->task);
    func_ov004_02200aa0(1, data_ov004_02293bd4->listTask);
    for (i = 0; i < 7; i++) {
        func_ov004_02200310(data_ov004_02293bd4->frames[i]);
    }
    if (data_ov004_02293bd4->logo != 0) {
        func_ov004_02200310(data_ov004_02293bd4->logo);
    }
    func_ov004_021f7914();
    func_ov004_021feff8(0);
    func_ov004_021e3bb8();
    if (data_ov004_02293bd4->outcome != 12) {
        func_ov004_021e37f0();
    }
    func_ov004_021f7284();
    func_ov004_021fdd38(data_ov004_02293bd4->map);
    for (i = 0; i < 2; i++) {
        func_ov004_021fdd38(data_ov004_02293bd4->palettes[i]);
    }
    func_ov004_021e3b10(data_ov004_0220ad70, GX_LoadOBJPltt);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x1d);
    *(u32 *)0x04000010 = 0;
    *(u32 *)0x04000018 = 0;
    *(u16 *)0x0400000c = (*(u16 *)0x0400000c & 0x43) | 0xe10;

    selected = data_ov004_02293bd4->outcome;
    switch (selected) {
    case 0:
    case 1:
        func_ov004_021e7908(selected, 0);
        func_ov004_021e7944(2, 0);
        func_ov004_021e7958(func_ov004_021eeb2c);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10: {
        int row = selected - 4;
        if (selected >= 9) {
            row -= 2;
        }
        func_ov004_021e7944(2, 0);
        func_ov004_021e7908(row, 0);
        func_ov004_021e7958(func_ov004_021ef8e4);
        break;
    }
    case 11: {
        WifiProfile *page = func_ov004_021f8b00();
        page->data.subnetBits = DWCi_BACKUPlConvMaskCidr(page->subnetMask);
        if (page->autoAddress) {
            MI_CpuFill8(page->data.address, 0, sizeof(page->data.address));
            MI_CpuFill8(page->data.gateway, 0, sizeof(page->data.gateway));
            MI_CpuFill8(page->subnetMask, 0, sizeof(page->subnetMask));
            page->data.subnetBits = 0;
        }
        if (page->autoDns) {
            MI_CpuFill8(page->data.dns1, 0, sizeof(page->data.dns1) + sizeof(page->data.dns2));
        }
        func_ov004_021e7944(2, 0);
        func_ov004_021e7908(0, 0);
        func_ov004_021e7958(func_ov004_021f5d64);
        break;
    }
    case 12:
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021f2b4c);
        break;
    case 13:
        if (data_ov004_02293bc8 == 0) {
            func_ov004_021e7944(2, 1);
            func_ov004_021e7958(func_ov004_021f50b0);
        } else {
            func_ov004_021f85c0(func_ov004_021f8b00()->slot);
            func_ov004_021e7944(0, 1);
            func_ov004_021e7958(func_ov004_021f5860);
        }
        break;
    }
    func_ov004_021ff92c(&data_ov004_02293bd4);
}
