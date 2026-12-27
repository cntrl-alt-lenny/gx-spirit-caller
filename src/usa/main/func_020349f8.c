extern int func_02033000(void *(*alloc)(int a, int b, int _unused, int d), void (*finish)(void *p),
        int c);
extern void *func_020349e8(int a, int b, int _unused, int d);
extern void Task_InvokeLocked(void *block);

int func_020349f8(void) {
    int (*invoke)(void *(*a)(int a, int b, int _unused, int d), void (*b)(void *p), int c) = func_02033000;
    return invoke(func_020349e8, Task_InvokeLocked, 0);
}
