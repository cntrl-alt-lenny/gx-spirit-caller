#include "../game/ov007_core.h"

int Ov007_UpdateMenu(EffectMenu *menu) {
    switch (menu->state) {
    case VIEWER_START:
        if (menu->timer == 3) {
            Ov007_StartMenu(menu);
            menu->state = VIEWER_RUN;
            menu->timer = 0;
        }
        break;
    case VIEWER_RUN:
        if (Ov007_ReadMenuKeys(menu)) {
            menu->state = VIEWER_DONE;
            menu->timer = 0;
        }
        break;
    case VIEWER_DONE:
        return 1;
    }
    menu->timer++;
    return 0;
}
