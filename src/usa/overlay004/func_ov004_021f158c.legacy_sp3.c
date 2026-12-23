#include "ov004_wifi.h"

extern const char data_ov004_0220ab10[];
extern u8 data_ov004_02293968;
extern int DWCi_BACKUPlConvMaskCidr(unsigned char *p);

void func_ov004_021f158c(void) {
    int i;
    u32 selected;

    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }

    func_ov004_02200840(0, data_ov004_02293974->task);
    func_ov004_02200840(1, data_ov004_02293974->listTask);
    for (i = 0; i < 7; i++) {
        func_ov004_022000b0(data_ov004_02293974->frames[i]);
    }
    if (data_ov004_02293974->logo != 0) {
        func_ov004_022000b0(data_ov004_02293974->logo);
    }
    func_ov004_021f76b4();
    func_ov004_021fed98(0);
    func_ov004_021e39a4();
    if (data_ov004_02293974->outcome != 12) {
        func_ov004_021e35dc();
    }
    func_ov004_021f7024();
    func_ov004_021fdad8(data_ov004_02293974->map);
    for (i = 0; i < 2; i++) {
        func_ov004_021fdad8(data_ov004_02293974->palettes[i]);
    }
    func_ov004_021e38fc(data_ov004_0220ab10, GX_LoadOBJPltt);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x1d);
    *(u32 *)0x04000010 = 0;
    *(u32 *)0x04000018 = 0;
    *(u16 *)0x0400000c = (*(u16 *)0x0400000c & 0x43) | 0xe10;

    selected = data_ov004_02293974->outcome;
    switch (selected) {
    case 0:
    case 1:
        func_ov004_021e76f4(selected, 0);
        func_ov004_021e7730(2, 0);
        func_ov004_021e7744(func_ov004_021ee8cc);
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
        func_ov004_021e7730(2, 0);
        func_ov004_021e76f4(row, 0);
        func_ov004_021e7744(func_ov004_021ef684);
        break;
    }
    case 11: {
        WifiProfile *page = func_ov004_021f88a0();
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
        func_ov004_021e7730(2, 0);
        func_ov004_021e76f4(0, 0);
        func_ov004_021e7744(func_ov004_021f5b04);
        break;
    }
    case 12:
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021f28ec);
        break;
    case 13:
        if (data_ov004_02293968 == 0) {
            func_ov004_021e7730(2, 1);
            func_ov004_021e7744(func_ov004_021f4e50);
        } else {
            func_ov004_021f8360(func_ov004_021f88a0()->slot);
            func_ov004_021e7730(0, 1);
            func_ov004_021e7744(func_ov004_021f5600);
        }
        break;
    }
    func_ov004_021ff6cc(&data_ov004_02293974);
}
