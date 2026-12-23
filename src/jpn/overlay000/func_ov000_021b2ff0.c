#include <nitro/types.h>
#include <nitro/os_format.h>

extern int func_02006af4(void *arg);
extern int func_ov000_021b2f44(char *buffer, int major, int minor, int group, int index);
extern const char *data_ov000_021be5fc[];
extern const s8 data_ov000_021c72a0[];

int func_ov000_021b2ff0(char *buffer, int major, int minor, int group, int index) {
    if (index >= 5) {
        OS_SPrintf((s8 *)buffer, data_ov000_021c72a0, group, data_ov000_021be5fc[index]);
        return func_02006af4(buffer);
    }
    return func_ov000_021b2f44(buffer, major, minor, group, index);
}
