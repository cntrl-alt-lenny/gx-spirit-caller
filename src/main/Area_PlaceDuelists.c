#include "game/duelist_schedule.h"
#include "game/duelist.h"
#include "game/system_calls.h"
#include "game/system_work.h"

/* Picks the duelists of an area and notes with each one's person where and who they are. */
void Area_PlaceDuelists(int area) {
    SavedSystem *sys = GetSystemWork();
    int count = 0;
    AreaDuelistCandidate candidates[16];
    int i;

    Area_PickDuelists(area, 1, candidates, &count);
    for (i = 0; i < count; i++) {
        DuelistState *person = &sys->people[Duelist_GetPerson(candidates[i].id) - 1];

        person->area = area;
        person->duelist = candidates[i].id;
    }
    sys->duelistsPlaced += count;
}
