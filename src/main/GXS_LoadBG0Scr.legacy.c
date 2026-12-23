#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

extern int data_0210249c;
extern u8 *G2S_GetBG0ScrPtr(void *a);

void GXS_LoadBG0Scr(void *a, int b, u32 c) {
    u8 *p = G2S_GetBG0ScrPtr(a);
    int handle = data_0210249c;
    if (handle != -1 && c > 0x1c) {
        MI_DmaCopy16(handle, a, p + b, c);
    } else {
        MIi_CpuCopy16(a, p + b, c);
    }
}
