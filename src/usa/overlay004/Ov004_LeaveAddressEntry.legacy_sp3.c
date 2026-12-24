#include "ov004_wifi.h"

typedef void (*LoadFunc)(void);

extern char gOv004_PathYbObjMainNcl3[];

void Ov004_LeaveAddressEntry(void) {
    int status;

    Ov004_CloseTopMessage();
    Ov004_FreeOamEntry(gOv004_AddressEntry->cursor);
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_LoadGraphics(gOv004_PathYbObjMainNcl3, GX_LoadOBJPltt);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_GetScreenArgs(&status, 0);
    if (status >= 3) {
        status++;
    }
    Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
    Ov004_SetScreenArgs(0, status + 3);
    Ov004_SetScreen(Ov004_OpenSlotSettings);
    Ov004_FreeAndClear(&gOv004_AddressEntry);
}
