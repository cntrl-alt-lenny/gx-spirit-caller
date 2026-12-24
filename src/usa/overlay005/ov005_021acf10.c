#include "../game/ov005_local.h"

int Ov005_SetKeyboardText(char *text, int kind) {
    gOv005_Keyboard.source = text;
    gOv005_Keyboard.kind = kind;
    return 1;
}
