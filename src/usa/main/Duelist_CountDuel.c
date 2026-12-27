#include "../game/system_calls.h"

void Duelist_CountDuel(int duelist) {
    SavedSystem *system = SAVED_SYSTEM();
    DuelistState *entry = &system->people[Duelist_GetPerson(duelist) - 1];

    Duelist_GetDuelsToday(duelist);
    system->lastOpponent = duelist;
    entry->duelsToday++;
    if (Duelist_IsSpirit(duelist)) {
        system->spiritDuelDay = system->day;
        system->duelsSinceSpirit = 0;
        *(u32 *)((char *)system + 0x900) |= 0x100;
    } else {
        unsigned count = system->duelsSinceSpirit + 1;

        if (count > 255) {
            system->duelsSinceSpirit = 255;
        } else {
            system->duelsSinceSpirit = count;
        }
    }
    system->storyChosen = 0;
}
