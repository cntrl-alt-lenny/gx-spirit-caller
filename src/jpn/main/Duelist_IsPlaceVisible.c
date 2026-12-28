/* The mail reward sets the saved duelist's placeVisible bit. */
#include "../game/system_work.h"
extern int Duelist_GetPerson(int duelist);

int Duelist_IsPlaceVisible(int duelist) {
    SavedSystem *system = GetSystemWork();
    int person = Duelist_GetPerson(duelist);
    return system->people[person - 1].placeVisible;
}
