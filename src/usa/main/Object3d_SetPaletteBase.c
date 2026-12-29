#include "../game/object_model.h"

void Object3d_SetPaletteBase(unsigned int x, int mode) {
    int shift = 4 - (mode == 2 ? 1 : 0);
    *(volatile unsigned int *)0x040004ac = x >> shift;
}
