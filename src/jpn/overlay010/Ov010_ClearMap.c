#include "../game/ov010_core.h"

void Ov010_ClearMap(int layer) {
    MIi_CpuClear16(0, Ov010_GetLayerMap(layer), MAP_SIZE);
}
