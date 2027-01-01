#include "game/shop_stock.h"
#include "game/store_clerk.h"
#include "game/scene2d.h"

/* How many presents the player can still claim from the clerk who is there now. Store_ChooseScripts
 * takes the points of a claimed one off. */
int Store_GetPresentCount(void) {
    GetSystemWork();
    switch (Store_GetClerk()) {
    case CLERK_TOME:
        return gSave.spentAtTome / POINTS_PER_PRESENT;
    case CLERK_SEIKO:
    case CLERK_SEIKO_LATE:
        return gSave.spentElsewhere / POINTS_PER_PRESENT;
    default:
        return 0;
    }
}
