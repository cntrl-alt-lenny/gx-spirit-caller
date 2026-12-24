#include "../game/ov008_core.h"

/* Starts the script of a pack that opens on the upper screen, with no pictures for the cards yet.
 * As in the original, the start gets the list of commands and not the script. */
void Ov008_StartOpeningScript(void) {
    int path;
    int i;

    gOv008_Info.opening = Script_Open(data_020f86f8);
    Script_Start((Script *)data_020f86f8);
    ScriptObject_SetValue((void *)Script_FindObject(gOv008_Info.opening, OBJECT_3D, 0), VALUE_PICTURE, 1);
    path = (int)gOv008_PathNoCard;
    for (i = 0; i < CARDS_IN_PACK + 1; i++) {
        Script_SetPath(i + 1, path);
    }
}
