#include "game/shop_stock.h"
#include "game/store_clerk.h"
#include "game/system_calls.h"

int Store_GetClerk(void) {
    SavedSystem *system = SAVED_SYSTEM();

    if (SysWork_IsWeekday() != 0) {
        if (SysWork_GetPartOfDay() < PART_OF_DAY_NIGHT) {
            return CLERK_TOME;
        }
    } else {
        /* Until the middle of slot 10 */
        if ((int)SysWork_GetTime() < 10 * 16 + 8) {
            return CLERK_SEIKO;
        }
    }
    if (system->staysUp) {
        return CLERK_SEIKO_LATE;
    }
    return CLERK_NONE;
}
