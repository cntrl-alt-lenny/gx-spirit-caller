#include "game/ov002_card_tables.h"
#include "game/ov002_chain.h"

/* Finds the functions of the effect's card, or returns 0. Each table is sorted by card number.
 * Category 2 uses the table of category 0 for EVENT_USE_SPELL_TRAP_TABLE. */
const CardEffect *Ov002_FindEffectRecord(Ov002Effect *effect) {
    int low = 0;
    int high;
    const CardEffect *table;
    u32 id = effect->id;

    switch (effect->category) {
    case 0:
        table = gOv002_Category0Effects;
        high = CATEGORY_0_EFFECTS - 1;
        break;
    case 1:
        table = gOv002_Category1EffectRecords;
        high = CATEGORY_1_EFFECTS - 1;
        break;
    case 2:
        if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
            table = gOv002_Category0Effects;
            high = CATEGORY_0_EFFECTS - 1;
        } else {
            table = gOv002_Category2EffectRecords;
            high = CATEGORY_2_EFFECTS - 1;
        }
        break;
    case 3:
        table = gOv002_PlayerStartedEffects;
        high = PLAYER_STARTED_EFFECTS - 1;
        break;
    }
    while (low < high) {
        int mid = (low + high) / 2;
        if (table[mid].card < id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (table[low].card == id) {
        return &table[low];
    }
    return 0;
}
