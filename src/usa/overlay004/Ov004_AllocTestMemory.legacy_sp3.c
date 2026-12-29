#include "../game/ov004_wifi_scene.h"
#include "ov004_wifi.h"

void *Ov004_AllocTestMemory(int unused, int size) {
    return Ov004_AllocMemory(size, 0x20);
}
