#include <nitro/pm.h>

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
} State;

extern State data_021a83e4;

int PM_SendUtilityCommandAsync(unsigned int cmd, int callback, int arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    data_021a83e4.field_4 = callback;
    data_021a83e4.field_8 = arg;
    PMi_SendPxiData(((cmd >> 16) & 0xff) | 0x02006300);
    PMi_SendPxiData((cmd & 0xffff) | 0x01010000);
    return 0;
}
