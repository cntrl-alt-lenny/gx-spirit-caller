#include "ov004_wifi.h"

void Ov004_SaveAossProfile(const AossSettings *src) {
    WifiProfile *s = &gOv004_Settings->current;

    MI_CpuFill8(s, 0, 0xef);
    MI_CpuCopyBytes(src->wep64Keys[0], s->data.aossKeys[0], 5);
    MI_CpuCopyBytes(src->wep64Keys[1], s->data.aossKeys[1], 5);
    MI_CpuCopyBytes(src->wep64Keys[2], s->data.aossKeys[2], 5);
    MI_CpuCopyBytes(src->wep64Keys[3], s->data.aossKeys[3], 5);
    MI_CpuCopyBytes(src->wep64Name, s->data.reserved60, 0x20);
    MI_CpuCopyBytes(src->wep128Keys[0], s->data.wepKeys[0], 0xd);
    MI_CpuCopyBytes(src->wep128Keys[1], s->data.wepKeys[1], 0xd);
    MI_CpuCopyBytes(src->wep128Keys[2], s->data.wepKeys[2], 0xd);
    MI_CpuCopyBytes(src->wep128Keys[3], s->data.wepKeys[3], 0xd);
    MI_CpuCopyBytes(src->wep128Name, s->data.ssid, 0x20);
    s->data.wepMode = 2;
    s->data.wepFormat = 0;
    s->data.status = 1;
    MI_CpuFill8(s->subnetMask, 0, 4);
    s->autoAddress = 1;
    s->autoDns = 1;
    Ov004_SaveProfile();
}
