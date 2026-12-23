#include "runtime/intrinsics.h"
extern unsigned char data_02101450[];
extern int func_0206456c(void *self, int b, int c, unsigned char *buf, int len);

int func_0206283c(void *self, int b, int c) {
    unsigned char buf[3];
    __memcpy(buf, data_02101450, 2);
    buf[2] = 0x68;
    return func_0206456c(self, b, c, buf, 3) != 0;
}
