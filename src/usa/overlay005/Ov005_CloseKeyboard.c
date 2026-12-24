#include "../game/ov005_local.h"
#include <runtime/string.h>

int Ov005_CloseKeyboard(Keyboard *keyboard) {
    int isTextEntered = 0;

    if (keyboard->files[0]) {
        SpriteSet_Free(keyboard->animationBank, &keyboard->sprite, keyboard->files);
        keyboard->files[1] = 0;
        keyboard->files[0] = 0;
    }
    if (keyboard->isDone) {
        strcpy(keyboard->source, keyboard->text);
        isTextEntered = 1;
    }
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    return isTextEntered;
}
