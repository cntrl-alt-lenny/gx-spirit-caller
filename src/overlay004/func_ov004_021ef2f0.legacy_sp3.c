#include "ov004_wifi.h"

extern int func_020ace00(const char *s);

int func_ov004_021ef2f0(int limit)
{
    unsigned char buf[4];
    unsigned char *code;
    int i;

    code = &data_ov004_02293bbc->digits[data_ov004_02293bbc->position * 3];
    if (code[0] != 0 && code[0] != ' ') {
        return 1;
    }
    func_02094688(code, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = ' ';
    }
    return func_020ace00((const char *)buf) >= limit;
}
