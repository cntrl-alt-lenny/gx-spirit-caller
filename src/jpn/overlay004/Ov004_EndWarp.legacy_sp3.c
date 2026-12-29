#include "../game/ov004_wifi_scene.h"
#include "ov004_wifi.h"

void Ov004_EndWarp(void) {
    if (Ov004_StopWarpClient() != 1) {
        OS_HaltForever();
    }
    Ov004_FreeAndClear(&gOv004_WarpStatus);
}
