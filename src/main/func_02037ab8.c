/* func_02037ab8: minimal pass-through thunk to func_02037a70. */

extern int func_02037a70(void *p);

int func_02037ab8(void *p) {
    return func_02037a70(p);
}
