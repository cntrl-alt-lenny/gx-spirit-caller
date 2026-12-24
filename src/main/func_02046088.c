/* func_02046088: minimal pass-through thunk to func_0205261c. */

extern void func_0205261c(void *p, int arg1, int arg2, int arg3);

void func_02046088(void *p, int arg1, int arg2, int arg3) {
    func_0205261c(p, arg1, arg2, arg3);
}
