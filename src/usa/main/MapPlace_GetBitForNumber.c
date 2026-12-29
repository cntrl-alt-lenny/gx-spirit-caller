/* Map numbers start at 102, the corresponding place indices start at 1. */
#include "../game/system_calls.h"

int MapPlace_GetBitForNumber(int number) {
    return 1 << (number - 102);
}
