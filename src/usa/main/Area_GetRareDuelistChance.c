#include "../game/duelist.h"
#include "../game/spirit_tables.h"
#include "../game/system_work.h"

unsigned int Area_GetRareDuelistChance(void) {
    SavedSystem *sw = GetSystemWork();
    int x = Spirit_GetEffect(6);
    return ((sw->rareDuelistPoints >> 1) * x) >> 12;
}
