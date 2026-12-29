#include "../game/ov002_records.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

void Ov002_RecordSummonByRemoval(int id) {
    if (Ov002_GetSummonRemovalCountPerPass(id) == 0) {
        return;
    }
    Ov002_AddToDuelRecord(26, 1);
}
