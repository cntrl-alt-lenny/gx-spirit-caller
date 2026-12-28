/* func_02037ab8: minimal pass-through thunk to Sound_WakeAndCheckLoadOrLowBuffer. */

extern int Sound_WakeAndCheckLoadOrLowBuffer(int lock);

int func_02037ab8(int p) {
    return Sound_WakeAndCheckLoadOrLowBuffer(p);
}
