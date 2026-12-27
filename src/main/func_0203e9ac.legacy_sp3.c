/* func_0203e9ac: sp3-tier (no r3-spill, sub sp,#4, pop{regs,pc}
 * single-step). Allocates a 0x10-byte object, then per mode (3/4/5)
 * fetches a position pair via OS_GetTick (returned in r0:r1) and
 * dispatches DwcAp_StartSearch with mode-specific offsets/table lookups.
 */

#include <nitro/os_time.h>

extern void *DwcAp_GetWorkBlock(int sel);
extern void DwcAp_StartSearch(void *a, void *b, int c, int d);
extern char data_020bee7c[];
extern char data_020bee84[];

void func_0203e9ac(int mode) {
    char *obj = (char *)DwcAp_GetWorkBlock(0x10);

    switch (mode) {
    case 3: {
        long long v = OS_GetTick();
        signed char sb;
        *(int *)(obj + 0xcb0) = (int)v;
        *(int *)(obj + 0xcb4) = (int)(v >> 32);
        sb = *(signed char *)(obj + 0xd00 + 0x11);
        DwcAp_StartSearch(data_020bee7c, data_020bee84, sb, 0x200000);
        break;
    }
    case 4: {
        long long v = OS_GetTick();
        unsigned char idx;
        int ip;
        unsigned short h;
        *(int *)(obj + 0xcb0) = (int)v;
        *(int *)(obj + 0xcb4) = (int)(v >> 32);
        idx = *(unsigned char *)(obj + 0xd0f);
        ip = idx * 0xc0;
        h = *(unsigned short *)(obj + ip + 0x4a6);
        DwcAp_StartSearch(obj + 0x474 + ip, obj + 0x47c + ip, h - 1, 0x300000);
        break;
    }
    case 5: {
        long long v = OS_GetTick();
        unsigned char idx;
        signed char sb;
        *(int *)(obj + 0xcb0) = (int)v;
        *(int *)(obj + 0xcb4) = (int)(v >> 32);
        idx = *(unsigned char *)(obj + 0xd0f);
        sb = *(signed char *)(obj + 0xd00 + 0x11);
        DwcAp_StartSearch(data_020bee7c, obj + 0x304 + idx * 0x24, sb, 0x300000);
        break;
    }
    }
}
