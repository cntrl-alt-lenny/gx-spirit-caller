#include "ov004_wifi.h"

extern int func_020acd0c(const char *str);

void func_ov004_021f7d44(const u8 *src, u8 *dst) {
    unsigned char buf[4];
    int i;
    int j;

    func_02094500(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        func_02094688(src + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = ' ';
        }
        dst[i] = func_020acd0c((const char *)buf);
    }
}
