#include "../game/ov016_core.h"

/* Does what a key or a button stands for: back, erase, or show the chosen friend. */
int Ov016_DoRosterAction(Roster *roster, int action) {
    u32 planes;

    switch (action) {
    case ROSTER_BACK:
        planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
        PLAY_SOUND(SOUND_RETURN);
        roster->state = ROSTER_GOING;
        gOv016_FriendInfo.leaving = 1;
        break;
    case ROSTER_ASK_ERASE:
        gOv016_Menu.flags |= MENU_ASKS_TO_ERASE;
        Ov016_OpenDialog(&gOv016_Dialog, DIALOG_SECOND_LOOK | DIALOG_YES_NO,
            GameText_Get(TEXT_ERASE));
        PLAY_SOUND(SOUND_UNABLE);
        break;
    case ROSTER_SHOW_FRIEND:
        SHOW_FRIEND(roster->top + roster->cursor);
        break;
    }
    return 0;
}
