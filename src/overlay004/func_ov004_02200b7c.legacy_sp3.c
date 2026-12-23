#include "ov004_wifi.h"

void func_ov004_02200b7c(int index) {
    struct UiTask *node;
    struct UiTask *task;
    int i;

    if (!data_ov004_02293cec[index].enabled) {
        return;
    }
    for (node = data_ov004_02293cec[index].first.next; node != &data_ov004_02293cec[index].last; node = node->next) {
        node->func(node, node->arg);
    }
    for (i = 0; i < data_ov004_02293cec[index].capacity; i++) {
        task = func_ov004_021fe914(data_ov004_02293cec[index].removed);
        if (task == 0) {
            return;
        }
        func_ov004_02200a54(index, task);
    }
}
