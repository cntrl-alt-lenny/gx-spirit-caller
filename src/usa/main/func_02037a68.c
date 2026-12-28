/* func_02037a68: minimal pass-through thunk to Sound_WakeAndCheckLoadOrLowBuffer. */

extern int Sound_WakeAndCheckLoadOrLowBuffer(int lock);

int func_02037a68(int p) {
    return Sound_WakeAndCheckLoadOrLowBuffer(p);
}
