#include <nitro/types.h>

extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern int func_02006b10(void *arg);
extern int func_ov000_021b3030(char *buffer, int major, int minor, int group, int index);
extern const char *data_ov000_021be6dc[];
extern const s8 data_ov000_021c7380[];

int func_ov000_021b30dc(char *buffer, int major, int minor, int group, int index) {
    if (index >= 5) {
        OS_SPrintf((s8 *)buffer, data_ov000_021c7380, group, data_ov000_021be6dc[index]);
        return func_02006b10(buffer);
    }
    return func_ov000_021b3030(buffer, major, minor, group, index);
}
