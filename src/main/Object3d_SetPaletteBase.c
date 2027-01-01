#include "game/hw_registers.h"
#include "game/object_model.h"

void Object3d_SetPaletteBase(unsigned int x, int mode) {
    int shift = 4 - (mode == 2 ? 1 : 0);
    REG_PLTT_BASE = x >> shift;
}
