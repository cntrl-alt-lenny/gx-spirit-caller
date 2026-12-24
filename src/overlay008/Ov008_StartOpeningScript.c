#include "game/ov008_core.h"

/* Starts the script of a pack that opens on the upper screen, with no pictures for the cards yet.
 * As in the original, the start gets the list of commands and not the script. */
void Ov008_StartOpeningScript(void) {
    int path;
    int i;

    gOv008_Info.opening = func_020211c8(data_020f87d8);
    func_0202147c((Script *)data_020f87d8);
    func_020216b0((void *)func_02021660(gOv008_Info.opening, OBJECT_3D, 0), VALUE_PICTURE, 1);
    path = (int)gOv008_PathNoCard;
    for (i = 0; i < CARDS_IN_PACK + 1; i++) {
        func_0202227c(i + 1, path);
    }
}
