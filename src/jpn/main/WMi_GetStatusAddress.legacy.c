#include "../game/wireless_library.h"
#include <nitro/wm.h>

int WMi_GetStatusAddress(void) {
    int r = WMi_CheckInitialized();
    return r != 0 ? 0 : (int)gWmSystemWork->status;
}
