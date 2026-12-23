#include "ov004_wifi.h"

UiTask *func_ov004_02200ad4(int index, UiTaskFunc a, void *b, u8 priority, u8 flag) {
    struct UiTask *node;
    struct UiTask *it;
    unsigned int irq;

    node = func_ov004_021fe914(data_ov004_02293cec[index].pool);
    node->func = a;
    node->arg = b;
    node->priority = priority;
    node->ownsArg = flag;
    irq = OS_DisableIrqMask(1);
    for (it = data_ov004_02293cec[index].first.next;; it = it->next) {
        if (priority < it->priority) {
            func_ov004_02200224(it, node);
            break;
        }
    }
    OS_EnableIrqMask(irq);
    return node;
}
