#include "../game/ov023_core.h"

extern void Overlay_Request(int overlay, int secondOverlay, int scene);   /* the next scene */
extern int Ov004_RunWifiScene(void);   /* the Wi-Fi connection */

/* Last step: frees everything and goes back to the Wi-Fi connection. */
int Ov023_FinishNameEntry(void) {
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    Overlay_Request(4, 1, (int)Ov004_RunWifiScene);
    return 1;
}
