#include "game/duelist.h"

/* Places duelists in the areas 1 to 5 and 17 to 32. */
void Area_PlaceAllDuelists(void) {
    int i;

    GetSystemWork();            /* result unused */
    for (i = 0; i < 5; i++) {
        Area_PlaceDuelists(i + 1);
    }
    for (i = 0; i < 16; i++) {
        Area_PlaceDuelists(i + 17);
    }
}
