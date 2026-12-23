#include "ov004_wifi.h"

extern int func_020aaddc(const char *s);

int func_ov004_021fdccc(const char *a, const char *b, int n) {
    int la = func_020aaddc(a);
    int lb = func_020aaddc(b);
    if (la < n || lb < n) {
        return 0;
    }
    return func_020a7440(a + (la - n), b + (lb - n), n) == 0;
}
