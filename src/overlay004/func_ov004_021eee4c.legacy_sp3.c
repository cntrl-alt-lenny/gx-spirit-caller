#include "ov004_wifi.h"

void func_ov004_021eee4c(void)
{
    unsigned char *p;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        p = &data_ov004_02293bbc->digits[i * 3];
        for (j = 0; j < 3; j++) {
            if (p[j] != '0' && p[j] != ' ' && p[j] != 0)
                break;
            p[j] = j == 2 ? '0' : ' ';
        }
    }
    func_ov004_021ef054();
}
