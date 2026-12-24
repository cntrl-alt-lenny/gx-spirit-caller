#include "ov004_wifi.h"

extern char gOv004_PathYbObjMainNcl2[];

void Ov004_LeaveTextEntry(void) {
    int a;
    int b;

    Ov004_CloseTopMessage();
    Ov004_FreeOamEntry(gOv004_TextEntry->cursor);
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_LoadGraphics(gOv004_PathYbObjMainNcl2, GX_LoadOBJPltt);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_GetScreenArgs(&a, &b);
    if (b == 0) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreenArgs(0, a);
        Ov004_SetScreen(Ov004_OpenSlotSettings);
    } else if (gOv004_TextEntry->outcome == 0) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreenArgs(1, 0);
        Ov004_SetScreen(Ov004_OpenAccessPoints);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreenArgs(0, 1);
        Ov004_SetScreen(Ov004_OpenSettingsSaved);
    }
    Ov004_FreeAndClear(&gOv004_TextEntry);
}
