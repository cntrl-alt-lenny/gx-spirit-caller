#include "../game/ov007_core.h"

int Ov007_InitMenu(EffectMenu *menu) {
    Fill32(0, &gOv007_Menu, sizeof(EffectMenu));
    menu->state = VIEWER_START;
    menu->timer = 0;
    return 1;
}
