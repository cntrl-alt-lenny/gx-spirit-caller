#include "../game/ov005_local.h"

int Ov005_SetKeyboardFontMemory(char *memory, int size) {
    gOv005_KeyboardState.fontMemory = memory;
    gOv005_KeyboardState.fontMemorySize = size;
    return 1;
}
