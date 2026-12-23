#include "ov004_wifi.h"

typedef struct {
    void *(*alloc)(int unused, u32 size);
    void (*release)(int unused, void *ptr);
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
    u8 unk_0b;
} Params;

extern const Params data_ov004_02209608;
extern int func_0203cce8(Params *params);
extern void func_0203cabc(int arg0, void *arg1);

void func_ov004_021f59a8(void) {
    WifiProfile *settings = func_ov004_021f88a0();
    int linkType;
    Params params;

    Copy32(&data_ov004_02209608, &params, sizeof(params));
    func_ov004_021e76cc(0, &linkType);
    if (linkType == 2) {
        params.unk_0a = 4;
    } else {
        params.unk_0a = settings->slot + 1;
    }
    if (func_0203cce8(&params) == 0) {
        func_02093b08();
    }
    if (linkType == 0) {
        func_0203cabc(settings->slot, settings);
    }
    func_ov004_02200900(0, func_ov004_021f5754, 0, 0x78);
}
