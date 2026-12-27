#include "../game/system_calls.h"

u32 Academy_GetOpenPlaces(void) {
    return SAVED_SYSTEM()->places;
}
