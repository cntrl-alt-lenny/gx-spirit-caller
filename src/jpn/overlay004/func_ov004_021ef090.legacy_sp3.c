#include "ov004_wifi.h"

extern int func_020acd0c(const char *s);

int func_ov004_021ef090(int limit)
{
    unsigned char buf[4];
    unsigned char *code;
    int i;

    code = &data_ov004_0229395c->digits[data_ov004_0229395c->position * 3];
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
    return func_020acd0c((const char *)buf) >= limit;
}
