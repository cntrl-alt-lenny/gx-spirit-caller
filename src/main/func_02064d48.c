/* func_02064d48: thunk — `func_02061f20(*(int *)(p + 0x0))`. */

extern void func_02061f20(int v);

void func_02064d48(int *p) {
    func_02061f20(*(int *)((char *)p + 0x0));
}
