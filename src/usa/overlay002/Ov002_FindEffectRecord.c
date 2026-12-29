#include "../game/ov002_chain.h"

extern Ov002EffectRecord gOv002_Category0Effects[];
extern Ov002EffectRecord gOv002_Category1EffectRecords[];
extern Ov002EffectRecord gOv002_Category2EffectRecords[];
extern Ov002EffectRecord gOv002_PlayerStartedEffects[];

/* Category 2 uses the first table for event 35. Each table is sorted by card ID. */
Ov002EffectRecord *Ov002_FindEffectRecord(Ov002Effect *effect) {
    int low = 0;
    int high;
    Ov002EffectRecord *table;
    u32 id = effect->id;

    switch (effect->category) {
    case 0:
        table = gOv002_Category0Effects;
        high = 811;
        break;
    case 1:
        table = gOv002_Category1EffectRecords;
        high = 476;
        break;
    case 2:
        if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
            table = gOv002_Category0Effects;
            high = 811;
        } else {
            table = gOv002_Category2EffectRecords;
            high = 192;
        }
        break;
    case 3:
        table = gOv002_PlayerStartedEffects;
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
