#include "ov004_wifi.h"

struct Owner {
    int unk0;
    void *list;
};

void func_ov004_02200204(struct Owner *owner, void *node) {
    func_ov004_02200224(owner->list, node);
}
