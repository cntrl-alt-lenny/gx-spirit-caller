#include "../game/duelist_schedule.h"
#include "../game/duelist.h"
#include "../game/system_calls.h"
#include "../game/system_work.h"
void Area_PlaceDuelists(int area) {
    SavedSystem *sys = GetSystemWork();
    int count = 0;
    AreaDuelistCandidate candidates[16];
    int i;

    Area_PickDuelists(area, 1, candidates, &count);
    for (i = 0; i < count; i++) {
        DuelistState *entry = &sys->people[Duelist_GetPerson(candidates[i].id) - 1];

        entry->area = area;
        entry->duelist = candidates[i].id;
    }
    sys->duelistsPlaced += count;
}
