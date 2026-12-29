#include "../game/ov002_records.h"

void Ov002_SetDuelRecord(int id, int value) {
    int bit;

    if (id < RECORD_COUNTERS) {
        gOv002_DuelRecordCounters.counters[id] = value;
        return;
    }
    bit = id - FIRST_RECORD_BIT;
    if (value != 0) {
        gOv002_DuelRecordCounters.bits[bit / 32] |= 1 << (bit % 32);
    } else {
        gOv002_DuelRecordCounters.bits[bit / 32] &= ~(1 << (bit % 32));
    }
}
