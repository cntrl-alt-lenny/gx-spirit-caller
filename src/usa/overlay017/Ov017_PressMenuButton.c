#include "../game/ov017_core.h"

/* Opens the list of the chosen button; returns 1 for the "back" button. */
int Ov017_PressMenuButton(ClosetMenu *menu) {
    if (menu->button == MENU_BACK) {
        PLAY_SOUND(SOUND_RETURN);
        return 1;
    }
    if (menu->button == CHOOSE_SPIRIT) {
        if (!HAS_SPIRITS()) {
            PLAY_SOUND(SOUND_UNABLE);
            goto end;               /* the code does not match with a return here */
        }
    }
    if (menu->button == CHOOSE_DISK) {
        if (HIDES_DISK(gOv017_Player.clothes)) {
            PLAY_SOUND(SOUND_UNABLE);
            goto end;
        }
    }
    {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        planes &= ~(PLANE_BG1 | PLANE_BG2);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);
    }
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    REG_DB_BLDCNT = 0;
    Ov017_OpenList(&gOv017_List, menu->button);
    menu->page = PAGE_LIST;
    PLAY_SOUND(SOUND_DECIDE);
end:
    return 0;
}
