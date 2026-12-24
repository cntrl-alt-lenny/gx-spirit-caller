/* func_02064cd4: thunk — `func_02061eac(*(int *)(p + 0x0))`. */

extern void func_02061eac(int v);

void func_02064cd4(int *p) {
    func_02061eac(*(int *)((char *)p + 0x0));
}
