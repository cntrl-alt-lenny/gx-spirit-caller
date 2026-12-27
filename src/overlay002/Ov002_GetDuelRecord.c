#include "game/ov002_records.h"

int Ov002_GetDuelRecord(int id) {
    int bit;

    if (id < RECORD_COUNTERS) {
        return data_ov002_022cd31c[id];
    }
    bit = id - FIRST_RECORD_BIT;
    return (data_ov002_022cd3f0[bit / 32] >> (bit % 32)) & 1;
}
