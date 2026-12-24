/* func_02037a68: minimal pass-through thunk to func_02037a20. */

extern int func_02037a20(void *p);

int func_02037a68(void *p) {
    return func_02037a20(p);
}
