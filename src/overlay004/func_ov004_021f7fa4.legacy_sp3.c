#include "ov004_wifi.h"

extern int func_020ace00(const char *str);

void func_ov004_021f7fa4(const u8 *src, u8 *dst) {
    unsigned char buf[4];
    int i;
    int j;

    func_020945f4(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        func_02094688(src + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = ' ';
        }
        dst[i] = func_020ace00((const char *)buf);
    }
}
