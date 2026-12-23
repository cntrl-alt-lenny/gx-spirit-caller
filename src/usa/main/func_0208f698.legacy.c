#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;

extern int data_021023bc;
extern u8 *G2S_GetBG2CharPtr(void *a);

void func_0208f698(void *a, int b, u32 c) {
    u8 *p = G2S_GetBG2CharPtr(a);
    int handle = data_021023bc;
    if (handle != -1 && c > 0x30) {
        MI_DmaCopy32(handle, a, p + b, c);
    } else {
        Copy32(a, p + b, c);
    }
}
