#include "../game/system_work.h"

void MapPlace_Close(int place) {
    SavedSystem *system = SAVED_SYSTEM();

    system->openPlaces &= ~MapPlace_GetBitForPlace(place);
}
