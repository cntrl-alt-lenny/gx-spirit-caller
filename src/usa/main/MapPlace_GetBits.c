#include "../game/system_work.h"

u32 *MapPlace_GetBits(void) {
    return &SAVED_SYSTEM()->openPlaces;
}
