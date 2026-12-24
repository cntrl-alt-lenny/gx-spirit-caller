#include "ov004_wifi.h"

extern u8 gOv004_TaskCapacities[];

void Ov004_InitTasks(void) {
    int i;

    gOv004_TaskLists = Ov004_AllocMemory(2 * sizeof(TaskList), 4);
    for (i = 0; i < 2; i++) {
        gOv004_TaskLists[i].capacity = gOv004_TaskCapacities[i];
        gOv004_TaskLists[i].tasks = Ov004_AllocMemory(gOv004_TaskCapacities[i] * sizeof(UiTask), 4);
        gOv004_TaskLists[i].pool =
            Ov004_CreateFilledPool(gOv004_TaskCapacities[i], gOv004_TaskLists[i].tasks,
                                   sizeof(UiTask));
        gOv004_TaskLists[i].removed = Ov004_CreateEmptyPool(gOv004_TaskCapacities[i]);
        gOv004_TaskLists[i].list = Ov004_CreateList();
        gOv004_TaskLists[i].first.priority = 0;
        gOv004_TaskLists[i].last.priority = 255;
        Ov004_AddFirstNode(gOv004_TaskLists[i].list, &gOv004_TaskLists[i].first);
        Ov004_AddLastNode(gOv004_TaskLists[i].list, &gOv004_TaskLists[i].last);
        gOv004_TaskLists[i].enabled = TRUE;
    }
}
