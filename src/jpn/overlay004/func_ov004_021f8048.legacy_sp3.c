#include "ov004_wifi.h"

void func_ov004_021f8048(const AossSettings *src)
{
    WifiProfile *s = &data_ov004_022939d0->current;

    func_02094500(s, 0, 0xef);
    func_02094688(src->wep64Keys[0], s->data.aossKeys[0], 5);
    func_02094688(src->wep64Keys[1], s->data.aossKeys[1], 5);
    func_02094688(src->wep64Keys[2], s->data.aossKeys[2], 5);
    func_02094688(src->wep64Keys[3], s->data.aossKeys[3], 5);
    func_02094688(src->wep64Name, s->data.reserved60, 0x20);
    func_02094688(src->wep128Keys[0], s->data.wepKeys[0], 0xd);
    func_02094688(src->wep128Keys[1], s->data.wepKeys[1], 0xd);
    func_02094688(src->wep128Keys[2], s->data.wepKeys[2], 0xd);
    func_02094688(src->wep128Keys[3], s->data.wepKeys[3], 0xd);
    func_02094688(src->wep128Name, s->data.ssid, 0x20);
    s->data.wepMode = 2;
    s->data.wepFormat = 0;
    s->data.status = 1;
    func_02094500(s->subnetMask, 0, 4);
    s->autoAddress = 1;
    s->autoDns = 1;
    func_ov004_021f8278();
}
