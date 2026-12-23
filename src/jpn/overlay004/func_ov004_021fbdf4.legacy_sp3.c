#include "ov004_wifi.h"

typedef void (*LogFunc)(int, const char *, ...);

extern char data_ov004_0220b158[];

void func_ov004_021fbdf4(MeasureCallback *r) {
    u16 channel;
    int ret;

    if (r->errcode != 0) {
        func_ov004_021fc9b0(r->errcode);
        func_ov004_021fc9d0(9);
        return;
    }
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b158, r->channel, r->busyRatio);
    }
    channel = r->channel;
    if (data_ov004_02293a08->busyRatio > r->busyRatio) {
        data_ov004_02293a08->busyRatio = r->busyRatio;
        data_ov004_02293a08->quietChannels = 1 << (channel - 1);
    } else {
        if (data_ov004_02293a08->busyRatio == r->busyRatio) {
            data_ov004_02293a08->quietChannels |= 1 << (channel - 1);
        }
    }
    ret = func_ov004_021fbed0(channel + 1);
    if (ret == 0x18) {
        func_ov004_021fc9d0(7);
        return;
    }
    if (ret == 2) {
        return;
    }
    func_ov004_021fc9d0(9);
}
