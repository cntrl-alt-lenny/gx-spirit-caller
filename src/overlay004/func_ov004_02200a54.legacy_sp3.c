#include "ov004_wifi.h"

struct Node02200a54 {
    struct Node02200a54 *prev;
    struct Node02200a54 *next;
};

void func_ov004_02200a54(int index, UiTask *task)
{
    if (task->ownsArg) {
        func_ov004_021ff92c(&task->arg);
    }
    func_ov004_02200260(&task->prev);
    func_ov004_021fe96c(data_ov004_02293cec[index].pool, task);
}
