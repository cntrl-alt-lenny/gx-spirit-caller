#include "ov004_wifi.h"

struct Node02200a54 {
    struct Node02200a54 *prev;
    struct Node02200a54 *next;
};

void func_ov004_022007f4(int index, UiTask *task)
{
    if (task->ownsArg) {
        func_ov004_021ff6cc(&task->arg);
    }
    func_ov004_02200000(&task->prev);
    func_ov004_021fe70c(data_ov004_02293a8c[index].pool, task);
}
