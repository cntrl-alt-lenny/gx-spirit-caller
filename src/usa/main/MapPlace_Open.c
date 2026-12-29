#include "../game/system_work.h"

void MapPlace_Open(int place) {
    SavedSystem *system = SAVED_SYSTEM();

    system->openPlaces |= MapPlace_GetBitForPlace(place);
}
