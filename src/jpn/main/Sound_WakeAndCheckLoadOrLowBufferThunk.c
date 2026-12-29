/* Sound_WakeAndCheckLoadOrLowBufferThunk: minimal pass-through thunk to Sound_WakeAndCheckLoadOrLowBuffer. */

#include "../game/sound_load.h"

int Sound_WakeAndCheckLoadOrLowBufferThunk(int p) {
    return Sound_WakeAndCheckLoadOrLowBuffer(p);
}
