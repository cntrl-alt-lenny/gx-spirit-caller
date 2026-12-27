#include "../game/ov002_records.h"

void Ov002_SetDuelRecord(int id, int value) {
    int bit;

    if (id < RECORD_COUNTERS) {
        data_ov002_022cd23c[id] = value;
        return;
    }
    bit = id - FIRST_RECORD_BIT;
    if (value != 0) {
        data_ov002_022cd310[bit / 32] |= 1 << (bit % 32);
    } else {
        data_ov002_022cd310[bit / 32] &= ~(1 << (bit % 32));
    }
}
