#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

extern int data_0210249c;
extern u8 *G2_GetBG2CharPtr(void *a);

void GX_LoadBG2Char(void *a, int b, u32 c) {
    u8 *p = G2_GetBG2CharPtr(a);
    int handle = data_0210249c;
    if (handle != -1 && c > 0x30) {
        MI_DmaCopy32(handle, a, p + b, c);
    } else {
        Copy32(a, p + b, c);
    }
}
