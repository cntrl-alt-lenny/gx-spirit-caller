#include "../game/ov002_records.h"

extern int Ov002_GetSummonRemovalCountPerPass(int cardId);

void func_ov002_021b0b54(int id) {
    if (Ov002_GetSummonRemovalCountPerPass(id) == 0) {
        return;
    }
    Ov002_AddToDuelRecord(26, 1);
}
