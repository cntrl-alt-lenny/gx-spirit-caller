extern int func_02033054(int (*a)(int a, int b, int _unused, int d), void (*b)(void *p), int c);
extern int func_02034a38(int a, int b, int _unused, int d);
extern void Task_InvokeLocked(void *p);

int func_02034a48(void) {
    int (*invoke)(int (*a)(int a, int b, int _unused, int d), void (*b)(void *p), int c) = func_02033054;
    return invoke(func_02034a38, Task_InvokeLocked, 0);
}
