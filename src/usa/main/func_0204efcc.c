#include <nitro/os_format.h>

extern char data_020ff8a0[];
extern char data_020ff8c0[];
extern char data_020ff8cc[];
extern char data_020ff8d8[];
extern char data_020ff90c[];

int func_0204efcc(char *buf, int pid, int players, int type) {
    return OS_SNPrintf((signed char *)buf, 0x100, (const signed char *)data_020ff90c,
                data_020ff8d8, 3, data_020ff8a0, pid, players, players,
                data_020ff8c0, type, data_020ff8cc, data_020ff8a0);
}
