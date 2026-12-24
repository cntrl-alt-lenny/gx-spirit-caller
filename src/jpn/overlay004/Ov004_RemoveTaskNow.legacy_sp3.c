#include "ov004_wifi.h"

/* For the tasks that are not running at this moment. */
void Ov004_RemoveTaskNow(int list, UiTask *task) {
    Ov004_FreeTask(list, task);
}
