#include "../game/ov012_core.h"

/* Fourth step: leaves the object and the choice in its menu for the next scene, and frees
 * everything. The mail button is the same as "Mail" in the PDA menu. */
int Ov012_FinishRoom(void) {
    Room *room = &gOv012_Room.room;

    gSharedState.result = OBJECT_NONE;
    gSharedState.choice = 0;
    if (Ov000_IsButtonChosen(gOv012_Room.room.buttons) != 0) {
        gSharedState.result = OBJECT_PDA;
        gSharedState.choice = PDA_MAIL;
    } else if (SysWork_GetNextScene() == 0) {
        if (room->object == OBJECT_CHEST) {
            gSharedState.choice = 0;
        } else {
            gSharedState.choice = Ov000_GetMenuChoice();
        }
        gSharedState.result = room->object;
    }
    Ov012_FreeRoom();
    return 1;
}
