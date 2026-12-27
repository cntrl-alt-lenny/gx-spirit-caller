/* func_02062728: minimal pass-through thunk to func_02064a24. */

extern void func_02064a24(void *p, int value);

void func_02062728(void *p, int arg1) {
    func_02064a24(p, arg1);
}
