#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

extern int data_0210249c;

void GX_LoadBG3Char(void *a, int b, u32 c) {
    u8 *p = G2_GetBG3CharPtr();
    int handle = data_0210249c;
    if (handle != -1 && c > 0x30) {
        MI_DmaCopy32(handle, a, p + b, c);
    } else {
        Copy32(a, p + b, c);
    }
}
