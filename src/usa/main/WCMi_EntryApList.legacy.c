#include <nitro/mi.h>

extern void *WCMi_GetSystemWork(void *a, int b);
extern int WcmSearchApList(void *field4);
extern int WcmAllocApList();
extern int func_0207c488();
extern void WcmAppendApList(void *p);

void WCMi_EntryApList(char *a, int b) {
    void *result;
    void *r6;

    result = WCMi_GetSystemWork(a, b);
    if (result == 0) return;

    if (*(unsigned char *)((char *)result + 0x226a) != 0) return;
    if (*(unsigned short *)(a + 0x3c) != 0) return;

    r6 = (void *)WcmSearchApList(a + 4);
    if (r6 == 0) {
        r6 = (void *)WcmAllocApList();
    }

    if (r6 == 0) {
        if (*(int *)((char *)result + 0x2278) == 1) {
            r6 = (void *)func_0207c488();
        }
    }

    if (r6 == 0) return;

    *(unsigned short *)((char *)r6 + 2) = (unsigned short)b;
    MIi_CpuCopyFast(a, (char *)r6 + 0x10, 0xc0);
    WcmAppendApList(r6);
}
