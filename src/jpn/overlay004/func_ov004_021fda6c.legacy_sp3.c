#include "ov004_wifi.h"

extern int func_020aace8(const char *s);

int func_ov004_021fda6c(const char *a, const char *b, int n) {
    int la = func_020aace8(a);
    int lb = func_020aace8(b);
    if (la < n || lb < n) {
        return 0;
    }
    return func_020a734c(a + (la - n), b + (lb - n), n) == 0;
}
