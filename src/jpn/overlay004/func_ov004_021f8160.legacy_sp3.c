#include "ov004_wifi.h"

void func_ov004_021f8160(const WarpSettings *src)
{
    WifiProfile *s = &data_ov004_022939d0->current;
    int size;
    int i;

    func_02094500(s, 0, 0xef);
    func_02094688(src, s->data.ssid, 0x20);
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
        func_02094688(src->wepKeys[i], s->data.wepKeys[i], size);
    }
    s->data.status = 2;
    func_02094500(s->subnetMask, 0, 4);
    s->autoAddress = 1;
    s->autoDns = 1;
    func_ov004_021f8278();
}
