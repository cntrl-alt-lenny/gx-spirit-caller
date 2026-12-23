#include "ov004_wifi.h"

typedef struct {
    char pad00[0x20];
    int unk20;
    int unk24;
    char pad28[0xec - 0x28];
} Info;

extern int func_ov004_021df130(Info *info);

int func_ov004_021e84c0(void)
{
    Info info;

    switch (data_ov004_02293b58->step) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (func_ov004_021df130(&info) != 1) {
            func_02093bfc();
        }
        if (info.unk20 >= 0 && info.unk20 <= 3 && info.unk24 == 1) {
            return 3;
        }
        return 5;
    case 7:
        return 4;
    }
}
