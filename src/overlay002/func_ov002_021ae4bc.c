#include "game/ov002_duel.h"
#include "ov002_core.h"

extern int func_0202b100(int a0);
extern int func_ov002_0229ce5c(void *buf, int self, int result);

int func_ov002_021ae4bc(int self, int idx)
{
    char buf[256];
    Ov002CardRecord *slot = &data_ov002_022cf16c.records[idx];
    int result = func_0202b100(slot->id);

    func_ov002_0229ce5c(buf, self, result);
    return func_ov002_0229ade0(0x31, 1, (int)buf, idx);
}
