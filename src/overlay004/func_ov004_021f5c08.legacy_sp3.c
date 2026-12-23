#include "ov004_wifi.h"

typedef struct {
    void *(*alloc)(void *unused, u32 size);
    void (*release)(int unused, void *ptr);
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
    u8 unk_0b;
} Params;

extern const Params data_ov004_02209868;
extern int func_0203cd38(Params *params);
extern void func_0203cb0c(int arg0, void *arg1);

void func_ov004_021f5c08(void) {
    WifiProfile *settings = func_ov004_021f8b00();
    int linkType;
    Params params;

    Copy32(&data_ov004_02209868, &params, sizeof(params));
    func_ov004_021e78e0(0, &linkType);
    if (linkType == 2) {
        params.unk_0a = 4;
    } else {
        params.unk_0a = settings->slot + 1;
    }
    if (func_0203cd38(&params) == 0) {
        func_02093bfc();
    }
    if (linkType == 0) {
        func_0203cb0c(settings->slot, settings);
    }
    func_ov004_02200b60(0, func_ov004_021f59b4, 0, 0x78);
}
