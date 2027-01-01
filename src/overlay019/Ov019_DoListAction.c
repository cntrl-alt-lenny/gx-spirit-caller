#include "game/ov019_core.h"

/* Does what a key or a button stands for; returns 1 when the scene has to end. */
int Ov019_DoListAction(DuelistList *list, int action) {
    switch (action) {
    case LIST_BACK:
        gSharedState.goalDuelist = 0;
        PLAY_SOUND(SOUND_RETURN);
        return 1;
    case LIST_GO:
        if (list->entries[list->top + list->cursor].showPlace
            && list->entries[list->top + list->cursor].place) {
            if (SysWork_GetTime() == TIME_END_OF_DAY && !GetSystemWork()->staysUp) {
                PLAY_SOUND(SOUND_UNABLE);
            } else {
                gSharedState.goalDuelist = list->entries[list->top + list->cursor].duelist;
                PLAY_SOUND(SOUND_DECIDE);
                return 1;
            }
        } else {
            PLAY_SOUND(SOUND_UNABLE);
        }
        break;
    case LIST_SHOW_INFO: {
        int duelist = list->entries[list->top + list->cursor].duelist;

        if (duelist != gOv019_Info.duelist) {
            gOv019_Info.duelist = duelist;
            gOv019_Info.duelistChanged = 1;
            gOv019_Info.x = PORTRAIT_START_X;
        }
        break;
    }
    }
    return 0;
}
