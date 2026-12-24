#include "ov004_wifi.h"

void Ov004_EnableTasks(int list, u8 enabled) {
    gOv004_TaskLists[list].enabled = enabled;
}
