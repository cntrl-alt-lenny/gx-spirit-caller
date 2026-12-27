#include <nitro/mi.h>

typedef struct {
    unsigned char padding[0xe7];
    unsigned char flag;
    unsigned char tail[0x18];
} Entry;

void initPage(Entry *base, int index) {
    MIi_CpuClear16(0, &base[index], 0x100);
    base[index].flag = 0xff;
}
