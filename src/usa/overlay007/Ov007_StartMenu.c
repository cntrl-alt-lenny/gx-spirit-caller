#include "../game/ov007_core.h"

/* Shows the menu and the first monster, the position in the middle. */
int Ov007_StartMenu(EffectMenu *menu) {
    menu->monster = 0;
    Ov007_SetMonster(&gOv007_View, gCardModels.entries[(short)menu->monster].id);
    menu->position = 1;
    Ov007_SetPosition(&gOv007_View, menu->position);
    Ov007_SetUpMenuLayer(menu);
    Ov007_WriteMenuText(menu);
    Ov007_ShowMenuLayer(menu, 1);
    return 1;
}
