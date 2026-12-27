#include "../game/system_work.h"

/* Convert the map number to a bit, unlike MapPlace_Open which takes a place index. */
extern int MapPlace_GetBitMask(int number);

u32 MapPlace_IsOpen(int number) {
    SavedSystem *system = SAVED_SYSTEM();
    int bit = MapPlace_GetBitMask(number);

    return system->openPlaces & bit;
}
