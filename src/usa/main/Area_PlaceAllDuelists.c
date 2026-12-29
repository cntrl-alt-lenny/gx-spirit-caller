/* Area_PlaceAllDuelists: two counted loops calling a helper.
 *   GetSystemWork() (discarded);
 *   for (i = 0; i < 5;  i++) Area_PlaceDuelists(i + 1);
 *   for (i = 0; i < 16; i++) Area_PlaceDuelists(i + 0x11);
 */
#include "../game/duelist.h"

struct SavedSystem;

void Area_PlaceAllDuelists(void) {
    int i;

    GetSystemWork();
    for (i = 0; i < 5; i++) {
        Area_PlaceDuelists(i + 1);
    }
    for (i = 0; i < 16; i++) {
        Area_PlaceDuelists(i + 0x11);
    }
}
