#include "../game/ov002_records.h"

void Ov002_AddToDuelRecord(int id, int amount) {
    int previous = Ov002_GetDuelRecord(id);

    Ov002_SetDuelRecord(id, amount + previous);
}
