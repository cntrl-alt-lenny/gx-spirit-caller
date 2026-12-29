#include "../game/duelist.h"
#include "../game/spirit_tables.h"
#include "../game/system_work.h"

struct SavedSystem;

int Duelist_GetCardGiftChance(int duelist) {
    int value;
    int result;
    const CharParam *entry;

    GetSystemWork();
    entry = &gDuelistParams[duelist];
    value = entry->cardChance;
    if (value + (Duelist_GetDuelCount(duelist) >> 1) > 30) {
        value = 30;
    } else {
        value += Duelist_GetDuelCount(duelist) >> 1;
    }
    result = Spirit_GetEffect(10);
    result += value;
    return result;
}
