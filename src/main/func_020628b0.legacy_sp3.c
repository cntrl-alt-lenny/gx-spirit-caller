#include "runtime/intrinsics.h"
extern unsigned char data_02101530[];
extern int Gt2_SendDatagram(void *self, int addr, int port, unsigned char *buf, int len);

int func_020628b0(void *self, int b, int c) {
    unsigned char buf[3];
    __memcpy(buf, data_02101530, 2);
    buf[2] = 0x68;
    return Gt2_SendDatagram(self, b, c, buf, 3) != 0;
}
