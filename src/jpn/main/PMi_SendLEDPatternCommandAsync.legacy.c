#include <nitro/pm.h>

typedef struct {
    char _pad0[0x4];
    int field_4;
    int field_8;
} data_021a83e4_t;

extern data_021a83e4_t data_021a8304;

int PMi_SendLEDPatternCommandAsync(int a, int b, int c) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    data_021a8304.field_4 = b;
    data_021a8304.field_8 = c;
    PMi_SendPxiData((a & 0xff) | 0x03006600);
    return 0;
}
