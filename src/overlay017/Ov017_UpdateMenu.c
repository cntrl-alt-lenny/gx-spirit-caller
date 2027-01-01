#include "game/ov017_core.h"

#define FADE_FRAMES 16

/* The lower screen, once a frame. Fades both screens in and out; returns 1 when they are black
 * again. */
int Ov017_UpdateMenu(ClosetMenu *menu) {
    int done = 0;

    switch (menu->state) {
    case MENU_FADE_IN:
        menu->timer++;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, menu->timer - FADE_FRAMES);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, menu->timer - FADE_FRAMES);
        if (menu->timer >= FADE_FRAMES) {
            menu->state = MENU_RUN;
            menu->timer = 0;
        }
        break;
    case MENU_RUN:
        if (Ov017_ReadMenuInput(menu) != 0) {
            menu->timer = 0;
            menu->state = MENU_FADE_OUT;
            PLAY_SOUND(SOUND_RETURN);
        }
        break;
    case MENU_FADE_OUT:
        menu->timer++;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -menu->timer);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -menu->timer);
        if (menu->timer >= FADE_FRAMES) {
            done = 1;
        }
        break;
    }
    return done;
}
