#include "../game/ov019_core.h"

/* The upper screen, once a frame. After a change it draws the texts in one frame and loads the
 * portrait in the next one, while the old one is hidden; then the portrait slides in. */
int Ov019_UpdateInfo(DuelistInfo *info) {
    if (info->duelistChanged != 0) {
        Ov019_DrawInfo(info);
    } else {
        if (info->portraitChanged != 0) {
            Ov019_LoadPortraits(info);
        }
        if (info->x < PORTRAIT_X) {
            info->x += 16;
        }
    }
    return 1;
}
