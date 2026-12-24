/* func_02060c90: minimal pass-through thunk to func_02055000. */

extern int func_02055000(void *p);

int func_02060c90(void *p) {
    return func_02055000(p);
}
