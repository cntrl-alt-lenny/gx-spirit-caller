#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int func_0202b0ac(int a0);
extern int func_ov002_0229cd4c(void *buf, int self, int result);

int func_ov002_021ae3dc(int self, int idx)
{
    char buf[256];
    Ov002CardRecord *slot = &data_ov002_022cf08c.records[idx];
    int result = func_0202b0ac(slot->id);

    func_ov002_0229cd4c(buf, self, result);
    return func_ov002_0229acd0(0x31, 1, (int)buf, idx);
}
