#include "ov004_wifi.h"

typedef void (*LogFunc)(int, const char *, ...);

extern char data_ov004_0220b3b8[];

void func_ov004_021fc054(MeasureCallback *r) {
    u16 channel;
    int ret;

    if (r->errcode != 0) {
        func_ov004_021fcc10(r->errcode);
        func_ov004_021fcc30(9);
        return;
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b3b8, r->channel, r->busyRatio);
    }
    channel = r->channel;
    if (data_ov004_02293c68->busyRatio > r->busyRatio) {
        data_ov004_02293c68->busyRatio = r->busyRatio;
        data_ov004_02293c68->quietChannels = 1 << (channel - 1);
    } else {
        if (data_ov004_02293c68->busyRatio == r->busyRatio) {
            data_ov004_02293c68->quietChannels |= 1 << (channel - 1);
        }
    }
    ret = func_ov004_021fc130(channel + 1);
    if (ret == 0x18) {
        func_ov004_021fcc30(7);
        return;
    }
    if (ret == 2) {
        return;
    }
    func_ov004_021fcc30(9);
}
