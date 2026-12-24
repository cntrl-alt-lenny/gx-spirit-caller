#include "ov004_wifi.h"

UiTask *Ov004_AddTask(int list, UiTaskFunc func, void *arg, u8 priority) {
    return Ov004_InsertTask(list, func, arg, priority, 0);
}
