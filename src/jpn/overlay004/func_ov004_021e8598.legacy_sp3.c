#include "ov004_wifi.h"

extern const char *const data_ov004_0220a698[];
extern const char data_ov004_0220a6b0[];
extern const char data_ov004_0220a6c0[];
extern const char data_ov004_0220a6d4[];
extern const char data_ov004_0220a6e8[];
extern const char data_ov004_0220a6fc[];
extern const char data_ov004_0220a710[];
extern const char data_ov004_0220a728[];
extern const char data_ov004_0220a740[];
extern const char data_ov004_0220a758[];
extern const char data_ov004_0220a770[];
extern const char data_ov004_0220a788[];
extern const char data_ov004_0220a7a0[];
extern const char data_ov004_0220a7b4[];
void func_ov004_021e8598(void) {
    func_ov004_021f88c8();
    func_ov004_021e7db4();
    func_ov004_021e3bac();
    func_ov004_021e3cc4();
    func_ov004_021e36fc();

    if (func_ov004_021e76bc() == 1 && func_ov004_021e7684(2) != 0) {
        data_ov004_022938fc = func_ov004_021e7d3c(data_ov004_0220a6b0);
    } else {
        data_ov004_022938fc = func_ov004_021e7d3c(data_ov004_0220a698[func_ov004_021e76bc()]);
    }

    func_ov004_021fe684(1, func_ov004_021e3944(data_ov004_0220a6c0));
    func_ov004_021fe684(0, func_ov004_021e3944(data_ov004_0220a6d4));
    func_ov004_021e38fc(data_ov004_0220a6e8, GXS_LoadBG1Char);
    func_ov004_021e38fc(data_ov004_0220a6fc, GXS_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220a710, GXS_LoadOBJ);
    func_ov004_021e38fc(data_ov004_0220a728, GXS_LoadOBJPltt);
    func_ov004_021e38fc(data_ov004_0220a740, GX_LoadBG2Char);
    func_ov004_021e38fc(data_ov004_0220a758, GX_LoadBGPltt);
    func_ov004_021e38fc(data_ov004_0220a770, GX_LoadOBJ);
    func_ov004_021e38fc(data_ov004_0220a788, GX_LoadOBJPltt);
    switch (func_ov004_021e76a4()) {
    case 0:
        func_ov004_021e38fc(data_ov004_0220a7a0, GXS_LoadBG1Scr);
        break;
    case 1:
        func_ov004_021e38fc(data_ov004_0220a7b4, GXS_LoadBG1Scr);
        break;
    }

    *(u16 *)0x0400100a = (*(u16 *)0x0400100a & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 3;
    func_ov004_021ff630(1, 2);
    func_ov004_021ff630(0, 2);
    func_ov004_021e7744(func_ov004_021e8554);
}
