#include "../game/ov002_duel.h"
#include "ov002_core.h"

void func_ov002_021df53c(int arg0, int arg1, int idx)
{
    Ov002CardRecord *slot = &data_ov002_022cf08c.records[idx];
    int id = slot->id;
    func_ov002_021d46ac((u16)((arg0 ? 0x8000 : 0) | 0x2e), (u16)arg1, (u16)id, (u16)idx);
}
