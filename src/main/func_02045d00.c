/* func_02045d00: minimal pass-through thunk to func_020525dc. */

extern void func_020525dc(void *p, void *arg1);

void func_02045d00(void *p, void *arg1) {
    func_020525dc(p, arg1);
}
