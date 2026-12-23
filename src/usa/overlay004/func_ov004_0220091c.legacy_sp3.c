#include "ov004_wifi.h"

void func_ov004_0220091c(int index) {
    struct UiTask *node;
    struct UiTask *task;
    int i;

    if (!data_ov004_02293a8c[index].enabled) {
        return;
    }
    for (node = data_ov004_02293a8c[index].first.next; node != &data_ov004_02293a8c[index].last; node = node->next) {
        node->func(node, node->arg);
    }
    for (i = 0; i < data_ov004_02293a8c[index].capacity; i++) {
        task = func_ov004_021fe6b4(data_ov004_02293a8c[index].removed);
        if (task == 0) {
            return;
        }
        func_ov004_022007f4(index, task);
    }
}
