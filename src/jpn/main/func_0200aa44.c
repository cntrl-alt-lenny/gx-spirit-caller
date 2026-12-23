/* func_0200aa44 — flag-test branch into two call paths; returns 1. */

#include <nitro/g2.h>
#include <nitro/mi.h>

extern unsigned char data_02103fcc[];   /* field at +0x38 */
extern int  data_02102bb0;
extern char data_020c43e4[];
extern void func_02004f3c(void *a, char *b, void *c, int d, int e, int f);

int func_0200aa44(void)
{
    if (*(unsigned int *)(data_02103fcc + 0x38) & 0x10) {
        void *p = G2_GetBG1CharPtr();
        func_02004f3c(&data_02102bb0, data_020c43e4, p, 0xc0, 0xb0, 0xa);
    } else {
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5b00, 0x100);
        Fill32(0, (char *)G2_GetBG1CharPtr() + 0x5f00, 0x100);
    }
    return 1;
}
