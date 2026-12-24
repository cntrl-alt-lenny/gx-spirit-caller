/* func_02033858: minimal pass-through thunk to func_02046a1c. */

extern int func_02046a1c(void);

int func_02033858(void *p) {
    return func_02046a1c();
}
