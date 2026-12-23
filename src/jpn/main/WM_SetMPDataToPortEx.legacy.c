#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern int WMi_SendCommand(int arg0, unsigned short count, int arg2, int arg3, ...); /* Callee copies trailing words; this caller supplies nine arguments. */

int WM_SetMPDataToPortEx(int a0, int a1, void *a2, unsigned int a3,
                   unsigned short a4, unsigned short a5, unsigned short a6)
{
    unsigned short ready = 1;
    int result;
    char *p;
    p = *(char **)((char *)WMi_GetSystemWork() + 4);
    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) return result;
    DC_InvalidateRange(p + 0x3c, 2);
    DC_InvalidateRange(p + 0x188, 2);
    if (*(unsigned short *)(p + 0x188) == 0) {
        DC_InvalidateRange(p + 0x182, 2);
        ready = *(unsigned short *)(p + 0x182);
        DC_InvalidateRange(p + 0x86, 2);
    }
    if (a2 == 0) return 6;
    if (ready == 0) return 7;
    DC_InvalidateRange(p + 0x7c, 2);
    if (a2 == *(void **)(p + 0x7c)) return 6;
    if (a3 > 0x200) return 6;
    if (a3 == 0) return 6;
    DC_StoreRange(a2, a3);
    result = WMi_SendCommand(15, 7, (int)a2, a3, a4, a5, a6, a0, a1);
    return result == 0 ? 2 : result;
}



