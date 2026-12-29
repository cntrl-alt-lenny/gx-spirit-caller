#include <nitro/wm_state.h>
#include <nitro/wm.h>

int WM_GetAllowedChannel(void) {
    int r = WMi_CheckInitialized();
    return r != 0 ? 0x8000 : *(unsigned short *)0x027ffcfa;
}
