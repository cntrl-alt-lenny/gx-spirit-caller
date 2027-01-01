#include "game/ov019_core.h"

#define FADE_FRAMES 16

/* The lower screen, once a frame. Fades both screens in and out; returns 1 when they are black
 * again. */
int Ov019_UpdateList(DuelistList *list) {
    int done = 0;

    switch (list->state) {
    case LIST_FADE_IN:
        list->timer++;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, list->timer - FADE_FRAMES);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, list->timer - FADE_FRAMES);
        /* The texts of the upper screen slide in. */
        REG_BG1OFS = SCROLL_X((list->timer - FADE_FRAMES) * 13);
        REG_BG2OFS = SCROLL_X((list->timer - FADE_FRAMES) * 13);
        if (list->timer >= FADE_FRAMES) {
            list->state = LIST_RUN;
            list->timer = 0;
        }
        break;
    case LIST_RUN:
        if (gOv019_Dialog.visible != 0) {
            if (Ov019_UpdateDialog(&gOv019_Dialog)) {
                Ov019_CloseDialog(&gOv019_Dialog);
                list->state = LIST_FADE_OUT;
                list->timer = 0;
            }
        } else {
            if (Ov019_ReadListInput(list)) {
                list->state = LIST_FADE_OUT;
                list->timer = 0;
            }
        }
        break;
    case LIST_FADE_OUT:
        list->timer++;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -list->timer);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -list->timer);
        if (list->timer >= FADE_FRAMES) {
            done = 1;
        }
        break;
    }
    return done;
}
