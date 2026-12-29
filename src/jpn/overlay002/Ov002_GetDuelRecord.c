#include "../game/ov002_records.h"

int Ov002_GetDuelRecord(int id) {
    int bit;

    if (id < RECORD_COUNTERS) {
        return gOv002_DuelRecordCounters.counters[id];
    }
    bit = id - FIRST_RECORD_BIT;
    return (gOv002_DuelRecordCounters.bits[bit / 32] >> (bit % 32)) & 1;
}
