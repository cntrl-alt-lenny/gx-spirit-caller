#include "ov004_wifi.h"

extern unsigned char data_ov004_02209884[];

void func_ov004_021f7624(void)
{
    UiPoint p;
    int n;

    if (func_ov004_021ffcbc(&data_ov004_02209a50)) {
        func_ov004_021ffae8(&p);
        if (p.x >= data_ov004_02293c28->corner.x - 0x1e) {
            n = data_ov004_02293c28->grabbedPosition + (p.y - data_ov004_02293c28->grabbedAt.y);
            if (n < 0) {
                n = 0;
            } else {
                int max = data_ov004_02293c28->length - data_ov004_02209884[data_ov004_02293c28->size];
                if (n >= max) {
                    n = max;
                }
            }
            func_ov004_021f75a8(n);
            func_ov004_021f7314(n);
            data_ov004_02293c28->event = 2;
            return;
        }
    }
    func_ov004_021f8b84();
    data_ov004_02293c28->state = 0;
    data_ov004_02293c28->event = 3;
}
