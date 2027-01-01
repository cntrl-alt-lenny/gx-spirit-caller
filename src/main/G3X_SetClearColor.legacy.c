#include "game/hw_registers.h"

void G3X_SetClearColor(int colour, int alpha, short depth, int polygonId, int fog) {
    int v = colour | (alpha << 16) | (polygonId << 24);
    if (fog != 0) {
        v |= 0x8000;
    }
    REG_CLEAR_COLOR = v;
    REG_CLEAR_DEPTH = depth;
}
