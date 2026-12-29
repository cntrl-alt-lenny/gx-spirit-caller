#include "../game/duelist.h"
#include "../game/system_calls.h"

void Duelist_AddToRecord(int duelist, int result, int change) {
    SavedSystem *system = SAVED_SYSTEM();
    int person = Duelist_GetPerson(duelist);
    u8 *results = system->people[person - 1].results;
    int total = results[result] + change;

    if (total > 255) {
        results[result] = 255;
    } else if (total < 0) {
        results[result] = 0;
    } else {
        results[result] = total;
    }
}
