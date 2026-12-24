#include "../game/ov015_core.h"

void Ov015_ClearMap(int layer) {
    MIi_CpuClear16(0, Ov015_GetLayerMap(layer), MAP_SIZE);
}
