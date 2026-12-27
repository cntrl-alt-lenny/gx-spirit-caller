#include "../game/ov002_records.h"

void Ov002_UpdateDuelRecordMax(int id, int value) {
    int previous = Ov002_GetDuelRecord(id);

    if (value <= previous) {
        return;
    }
    Ov002_SetDuelRecord(id, value);
}
