#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern int func_0204ead0(int a, int b, int c, int d, int *e, int f);
extern int func_0204d438(int);

int func_0204b850(int a0, int a1) {
    int extra;
    int flag;
    if (a1 == 13) {
        extra = *(int *)((char *)DwcMatch_GetWork() + 0x20c);
        flag = 1;
    } else {
        flag = 0;
    }
    if (func_0204d438(func_0204ead0(a1, a0, 0, 0, &extra, flag)) != 0) {
        return 0;
    }
    {
        char *h = (char *)DwcMatch_GetWork();
        long long v = OS_GetTick();
        *(int *)(h + 0x1e8) = (int)v;
        *(int *)(h + 0x1ec) = (int)(v >> 32);
    }
    return 1;
}
