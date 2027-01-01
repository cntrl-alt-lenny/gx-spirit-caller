#include "game/scene.h"
#include "game/ov023_core.h"

/* Last step: frees everything and goes back to the Wi-Fi connection. */
int Ov023_FinishNameEntry(void) {
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    Overlay_Request(4, 1, Ov004_RunWifiScene);
    return 1;
}
