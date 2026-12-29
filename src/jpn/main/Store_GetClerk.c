#include "../game/shop_stock.h"
#include "../game/system_calls.h"

/* As in ov013_core.h. Seiko is also there late when the story keeps the player up. */
enum { CLERK_NONE, CLERK_TOME, CLERK_SEIKO, CLERK_SEIKO_LATE };

int Store_GetClerk(void) {
    SavedSystem *system = SAVED_SYSTEM();

    if (SysWork_IsWeekday() != 0) {
        if (SysWork_GetPartOfDay() < 2) {
            return CLERK_TOME;
        }
    } else {
        if ((int)SysWork_GetTime() < 168) {
            return CLERK_SEIKO;
        }
    }
    if (system->staysUp) {
        return CLERK_SEIKO_LATE;
    }
    return CLERK_NONE;
}
