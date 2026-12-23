#include "ov004_wifi.h"

extern unsigned char data_ov004_02209624[];

void func_ov004_021f73c4(void)
{
    UiPoint p;
    int n;

    if (func_ov004_021ffa5c(&data_ov004_022097f0)) {
        func_ov004_021ff888(&p);
        if (p.x >= data_ov004_022939c8->corner.x - 0x1e) {
            n = data_ov004_022939c8->grabbedPosition + (p.y - data_ov004_022939c8->grabbedAt.y);
            if (n < 0) {
                n = 0;
            } else {
                int max = data_ov004_022939c8->length - data_ov004_02209624[data_ov004_022939c8->size];
                if (n >= max) {
                    n = max;
                }
            }
            func_ov004_021f7348(n);
            func_ov004_021f70b4(n);
            data_ov004_022939c8->event = 2;
            return;
        }
    }
    func_ov004_021f8924();
    data_ov004_022939c8->state = 0;
    data_ov004_022939c8->event = 3;
}
