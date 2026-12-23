#include <nitro/os_format.h>

extern int func_02006af4(void *arg);
extern const char data_ov000_021c7248[];
extern const char data_ov000_021c7260[];
extern const char data_ov000_021c7268[];

int func_ov000_021b2eac(char *path, int value) {
    OS_SPrintf(path, data_ov000_021c7248, (value & 0xff0000) >> 16,
               (value & 0xff00) >> 8, value & 0xff);
    if (func_02006af4(path)) {
        return 1;
    }
    OS_SPrintf(path, data_ov000_021c7260, data_ov000_021c7268);
    return 0;
}
