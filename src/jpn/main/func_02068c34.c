/* func_02068c34: thunk — `func_0206b7a0(p + 0x4c)`. */

extern void func_0206b7a0(void *p, int, int, int);

void func_02068c34(void *p, int arg1, int arg2, int arg3) {
    func_0206b7a0((char *)p + 0x4c, arg1, arg2, arg3);
}
