#include <runtime/stdio.h>

typedef struct {
    unsigned int s_addr;
} inaddr_02064f84_t;

extern char data_021014a8[];
extern char data_021014b0[];
extern char data_021014b4[];
extern int data_0219e848;
extern char data_0219e84c[2][0x16];
extern char *SOC_InetNtoA(inaddr_02064f84_t address);

char *func_02064f10(unsigned int addr, int port, char *buf) {
    inaddr_02064f84_t in;
    int idx;

    if (buf == 0) {
        idx = data_0219e848 ^ 1;
        buf = data_0219e84c[idx];
        data_0219e848 = idx;
    }
    if (addr != 0) {
        in.s_addr = addr;
        if (port != 0) {
            sprintf(buf, data_021014a8, SOC_InetNtoA(in), port);
        } else {
            sprintf(buf, data_021014b0, SOC_InetNtoA(in));
        }
    } else if (port == 0) {
        buf[0] = 0;
    } else {
        sprintf(buf, data_021014b4, port);
    }
    return buf;
}
