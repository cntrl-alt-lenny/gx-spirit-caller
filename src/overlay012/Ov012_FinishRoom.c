#include "game/ov012_core.h"

/* Fourth step: leaves the object and the choice in its menu for the next scene, and frees
 * everything. The mail button is the same as "Mail" in the PDA menu. */
int Ov012_FinishRoom(void) {
    Room *room = &gOv012_Room;

    data_021040ac.result = OBJECT_NONE;
    data_021040ac.choice = 0;
    if (func_ov000_021ac760(gOv012_Room.buttons) != 0) {
        data_021040ac.result = OBJECT_PDA;
        data_021040ac.choice = PDA_MAIL;
    } else if (func_02018b48() == 0) {
        if (room->object == OBJECT_CHEST) {
            data_021040ac.choice = 0;
        } else {
            data_021040ac.choice = func_ov000_021ae4ac();
        }
        data_021040ac.result = room->object;
    }
    Ov012_FreeRoom();
    return 1;
}
