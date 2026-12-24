#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;
extern u8 gOv004_AccessPointCursor;

void Ov004_OpenAccessPoints(void) {
    int state;

    gOv004_AccessPoints = Ov004_AllocCleared(0x5c, 4);
    Ov004_GetScreenArgs(&state, 0);
    if (state == 0) {
        gOv004_AccessPointCursor = 0;
        gOv004_AccessPointScroll = 0;
    }
    gOv004_AccessPoints->visibleCount = Ov004_GetNetworks(&gOv004_AccessPoints->networks);
    Ov004_LoadAccessPoints();
    Ov004_ShowSlotSettingsTitle();
    Ov004_OpenTopMessage(MSG_CHOOSE_ACCESS_POINT, -1, 0);
    Ov004_EnterStep(UI_STEP_3);
    Ov004_CreateAccessPointScrollBar();
    Ov004_CreateAccessPointIcons();
    gOv004_AccessPoints->canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    gOv004_AccessPoints->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendAccessPointScroll, 0,
                                              0x6e);
    Ov004_DrawAccessPoints();
    Ov004_ShowAccessPointCursor();
    Ov004_SetScreen(Ov004_FadeInAccessPoints);
}
