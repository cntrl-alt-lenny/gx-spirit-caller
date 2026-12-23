/* func_0200aa60 — flag-test branch into two call paths; returns 1. */

#include <nitro/g2.h>
#include <nitro/mi.h>

extern unsigned char data_021040ac[];   /* field at +0x38 */
extern int  data_02102c90;
extern char data_020c44c4[];
extern void func_02004f58(void *a, char *b, void *c, int d, int e, int f);

int func_0200aa60(void)
{
    if (*(unsigned int *)(data_021040ac + 0x38) & 0x10) {
        void *p = G2_GetBG1CharPtr();
        func_02004f58(&data_02102c90, data_020c44c4, p, 0xc0, 0xb0, 0xa);
    } else {
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5b00, 0x100);
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5f00, 0x100);
    }
    return 1;
}
