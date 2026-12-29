#include "../game/system_calls.h"
#include "../game/system_work.h"

u32 SysWork_GetBackgroundVariant(void) {
    return SAVED_SYSTEM()->backgroundVariant;
}
