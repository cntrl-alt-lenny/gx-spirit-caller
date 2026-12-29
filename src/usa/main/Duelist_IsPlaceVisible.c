/* The mail reward sets the saved duelist's placeVisible bit. */
#include "../game/duelist.h"
#include "../game/system_calls.h"
#include "../game/system_work.h"

int Duelist_IsPlaceVisible(int duelist) {
    SavedSystem *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    return system->people[person - 1].placeVisible;
}
