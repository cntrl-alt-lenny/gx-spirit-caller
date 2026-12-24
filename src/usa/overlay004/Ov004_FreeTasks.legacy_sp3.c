#include "ov004_wifi.h"

void Ov004_FreeTasks(void) {
    int i;

    for (i = 0; i < 2; i++) {
        Ov004_FreeList(gOv004_TaskLists[i].list);
        Ov004_FreePool(gOv004_TaskLists[i].pool);
    }
    Ov004_FreeAndClear(&gOv004_TaskLists);
}
