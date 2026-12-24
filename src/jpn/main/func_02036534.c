/* func_02036534: minimal pass-through thunk to func_02036248. */

extern void func_02036248(void *p, int);

void func_02036534(void *p, int arg1) {
    func_02036248(p, arg1);
}
