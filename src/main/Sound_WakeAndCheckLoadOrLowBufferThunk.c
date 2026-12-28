/* Sound_WakeAndCheckLoadOrLowBufferThunk: minimal pass-through thunk to Sound_WakeAndCheckLoadOrLowBuffer. */

extern int Sound_WakeAndCheckLoadOrLowBuffer(int lock);

int Sound_WakeAndCheckLoadOrLowBufferThunk(int p) {
    return Sound_WakeAndCheckLoadOrLowBuffer(p);
}
