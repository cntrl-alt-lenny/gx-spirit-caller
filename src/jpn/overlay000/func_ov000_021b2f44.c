#include <nitro/types.h>
#include <nitro/os_format.h>

extern int func_02006af4(void *arg);
extern const u16 data_ov000_021b5708[][16];
extern const char *data_ov000_021be5fc[];
extern const s8 data_ov000_021c7284[];

int func_ov000_021b2f44(char *buffer, int major, int minor, int group, int index) {
    int version = major * 100 + minor;
    int result = 0;
    const u16 *row = data_ov000_021b5708[group - 1];
    int i;
    int value;

    for (i = 0; row[i] != 0 && row[i] <= version; i++) {
    }
    if (i > 0) {
        value = row[i - 1];
        if (value != 0) {
            OS_SPrintf((s8 *)buffer, data_ov000_021c7284, group, value, data_ov000_021be5fc[index]);
            result = func_02006af4(buffer);
        }
    }
    return result;
}
