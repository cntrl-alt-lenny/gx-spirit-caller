#include <nitro/types.h>

extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern int func_02006b10(void *arg);
extern const u16 data_ov000_021b57fc[][16];
extern const char *data_ov000_021be6dc[];
extern const s8 data_ov000_021c7364[];

int func_ov000_021b3030(char *buffer, int major, int minor, int group, int index) {
    int version = major * 100 + minor;
    int result = 0;
    const u16 *row = data_ov000_021b57fc[group - 1];
    int i;
    int value;

    for (i = 0; row[i] != 0 && row[i] <= version; i++) {
    }
    if (i > 0) {
        value = row[i - 1];
        if (value != 0) {
            OS_SPrintf((s8 *)buffer, data_ov000_021c7364, group, value, data_ov000_021be6dc[index]);
            result = func_02006b10(buffer);
        }
    }
    return result;
}
