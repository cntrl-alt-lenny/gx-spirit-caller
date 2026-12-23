/* WM_GetAllowedChannel: StyleA -> dc8c() ? 0x8000 : *(u16*)0x027ffcfa. */
#include <nitro/wm.h>

int WM_GetAllowedChannel(void) {
    int r = WMi_CheckInitialized();
    return r != 0 ? 0x8000 : *(unsigned short *)0x027ffcfa;
}
