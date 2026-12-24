#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int Card_GetName(int a0);
extern void Ov002_FormatText(void *buf, int self, int result);

int func_ov002_021ae3dc(int self, int idx)
{
    char buf[256];
    Ov002CardRecord *slot = &data_ov002_022cf08c.records[idx];
    int result = Card_GetName(slot->id);

    Ov002_FormatText(buf, self, result);
    return func_ov002_0229acd0(0x31, 1, (int)buf, idx);
}
