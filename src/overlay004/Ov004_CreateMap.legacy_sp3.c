#include "ov004_wifi.h"

void Ov004_CreateMap(void *map) {
    gOv004_Map = Ov004_AllocCleared(sizeof(MapCopy), 4);
    MIi_CpuCopyFast(map, gOv004_Map->map, SCREEN_MAP_SIZE);
    gOv004_Map->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendMap, 0, UI_TASK_PRIORITY);
}
