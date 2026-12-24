#include "ov004_wifi.h"

void Ov004_OpenConnectionMenu(void) {
    gOv004_ConnectionMenu = Ov004_AllocCleared(0x20, 4);
    gOv004_ConnectionMenu->outcome = 0;
    Ov004_LoadConnectionMenu();
    Ov004_ShowTitle(UI_TITLE_CONNECTION);
    Ov004_OpenTopMessage(MSG_CONNECTION_MENU, -1, 0);
    Ov004_EnterStep(UI_STEP_1);
    Ov004_CreateConnectionMenuSprites();
    Ov004_ShowConnectionMenuCursor();
    Ov004_SetScreen(Ov004_FadeInConnectionMenu);
}
