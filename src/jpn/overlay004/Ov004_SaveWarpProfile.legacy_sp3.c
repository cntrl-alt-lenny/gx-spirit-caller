#include "ov004_wifi.h"

void Ov004_SaveWarpProfile(const WarpSettings *src) {
    WifiProfile *s = &gOv004_Settings->current;
    int size;
    int i;

    MI_CpuFill8(s, 0, 0xef);
    MI_CpuCopyBytes(src, s->data.ssid, 0x20);
    switch (src->security) {
    case 1:
        s->data.wepMode = 1;
        size = 5;
        break;
    case 2:
        s->data.wepMode = 2;
        size = 0xd;
        break;
    case 3:
        s->data.wepMode = 3;
        size = 0x10;
        break;
    default:
        s->data.wepMode = 0;
        size = 0;
        break;
    }
    s->data.wepFormat = 0;
    for (i = 0; i < 4; i++) {
        MI_CpuCopyBytes(src->wepKeys[i], s->data.wepKeys[i], size);
    }
    s->data.status = 2;
    MI_CpuFill8(s->subnetMask, 0, 4);
    s->autoAddress = 1;
    s->autoDns = 1;
    Ov004_SaveProfile();
}
