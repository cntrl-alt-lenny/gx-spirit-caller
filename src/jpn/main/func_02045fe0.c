/* func_02045fe0: minimal pass-through thunk to func_020525a8. */

extern void func_020525a8(void *p, int arg1, int arg2, int arg3);

void func_02045fe0(void *p, int arg1, int arg2, int arg3) {
    func_020525a8(p, arg1, arg2, arg3);
}
