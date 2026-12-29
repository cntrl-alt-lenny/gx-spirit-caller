#include "../game/ov004_wifi_scene.h"
#include "ov004_wifi.h"

void Ov004_FreeTestMemory(int unused, void *ptr, int size) {
    Ov004_FreeMemory(ptr);
}
