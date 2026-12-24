#include "../game/ov012_core.h"

/* Fourth step: leaves the object and the choice in its menu for the next scene, and frees
 * everything. The mail button is the same as "Mail" in the PDA menu. */
int Ov012_FinishRoom(void) {
    Room *room = &gOv012_Room;

    data_02103fcc.result = OBJECT_NONE;
    data_02103fcc.choice = 0;
    if (func_ov000_021ac680(gOv012_Room.buttons) != 0) {
        data_02103fcc.result = OBJECT_PDA;
        data_02103fcc.choice = PDA_MAIL;
    } else if (func_02018b14() == 0) {
        if (room->object == OBJECT_CHEST) {
            data_02103fcc.choice = 0;
        } else {
            data_02103fcc.choice = func_ov000_021ae3a0();
        }
        data_02103fcc.result = room->object;
    }
    Ov012_FreeRoom();
    return 1;
}
