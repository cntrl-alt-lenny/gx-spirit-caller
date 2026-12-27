#include "../game/ov002_chain.h"

extern Ov002EffectRecord data_ov002_022c346c[];
extern Ov002EffectRecord data_ov002_022c07b4[];
extern Ov002EffectRecord data_ov002_022be09c[];
extern Ov002EffectRecord data_ov002_022bf2b4[];

/* Category 2 uses the first table for event 35. Each table is sorted by card ID. */
Ov002EffectRecord *Ov002_FindEffectRecord(Ov002Effect *effect) {
    int low = 0;
    int high;
    Ov002EffectRecord *table;
    u32 id = effect->id;

    switch (effect->category) {
    case 0:
        table = data_ov002_022c346c;
        high = 811;
        break;
    case 1:
        table = data_ov002_022c07b4;
        high = 476;
        break;
    case 2:
        if (effect->event == 35) {
            table = data_ov002_022c346c;
            high = 811;
        } else {
            table = data_ov002_022be09c;
            high = 192;
        }
        break;
    case 3:
        table = data_ov002_022bf2b4;
        high = 223;
        break;
    }
    while (low < high) {
        int mid = (low + high) / 2;
        if (table[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (table[low].id == id) {
        return &table[low];
    }
    return 0;
}
