#include "../game/system_calls.h"
#include "../game/system_work.h"

/* Convert the map number to a bit, unlike MapPlace_Open which takes a place index. */

u32 MapPlace_IsOpen(int number) {
    SavedSystem *system = SAVED_SYSTEM();
    int bit = MapPlace_GetBitForNumber(number);

    return system->openPlaces & bit;
}
