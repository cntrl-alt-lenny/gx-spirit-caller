#include "../game/ov002_records.h"

extern int Ov002_GetSummonRemovalCountPerPass(int cardId);

void Ov002_RecordSummonByRemoval(int id) {
    if (Ov002_GetSummonRemovalCountPerPass(id) == 0) {
        return;
    }
    Ov002_AddToDuelRecord(26, 1);
}
