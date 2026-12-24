#include "ov004_wifi.h"

/* Has a task removed after all tasks of its list have run. */
void Ov004_RemoveTask(int list, UiTask *task) {
    Ov004_ReturnToPool(gOv004_TaskLists[list].removed, task);
}
