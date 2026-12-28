#include "../game/system_work.h"
extern int Spirit_GetEffect(int id);

unsigned int Area_GetRareDuelistChance(void) {
    SavedSystem *sw = GetSystemWork();
    int x = Spirit_GetEffect(6);
    return ((sw->rareDuelistPoints >> 1) * x) >> 12;
}
