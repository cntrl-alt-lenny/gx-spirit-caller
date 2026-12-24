/* func_02036584: minimal pass-through thunk to func_02036298. */

extern void func_02036298(void *p, int);

void func_02036584(void *p, int arg1) {
    func_02036298(p, arg1);
}
