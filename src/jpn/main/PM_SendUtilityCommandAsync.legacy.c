#include <nitro/pm.h>

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
} State;

extern State data_021a8304;

int PM_SendUtilityCommandAsync(unsigned int cmd, int a1, int a2) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    data_021a8304.field_4 = a1;
    data_021a8304.field_8 = a2;
    PMi_SendPxiData(((cmd >> 16) & 0xff) | 0x02006300);
    PMi_SendPxiData((cmd & 0xffff) | 0x01010000);
    return 0;
}
