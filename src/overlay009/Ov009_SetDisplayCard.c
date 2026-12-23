#include "game/ov009_core.h"

/* Changes the card on the upper screen. "always": also when it is the same one. */
int Ov009_SetDisplayCard(Display *display, int card, int always) {
    if (card != display->card || always != 0) {
        display->card = card;
        {
            void *object = (void *)func_02021660(display->script, OBJECT_3D, 2);

            func_020216b0(object, VALUE_PICTURE, PATH_CARD);
            func_020216b0(object, VALUE_FLAGS, 0x41);
            OS_SPrintf(display->path, gOv009_CardPathFormat, display->card);
        }
    }
    return 1;
}
