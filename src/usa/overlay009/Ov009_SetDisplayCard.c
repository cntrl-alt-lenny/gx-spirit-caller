#include "../game/ov009_core.h"

/* Changes the card on the upper screen. "always": also when it is the same one. */
int Ov009_SetDisplayCard(Display *display, int card, int always) {
    if (card != display->card || always != 0) {
        display->card = card;
        {
            void *object = (void *)Script_FindObject(display->script, OBJECT_3D, 2);

            ScriptObject_SetValue(object, VALUE_PICTURE, PATH_CARD);
            ScriptObject_SetValue(object, VALUE_FLAGS, 0x41);
            OS_SPrintf(display->path, gOv009_CardPathFormat, display->card);
        }
    }
    return 1;
}
