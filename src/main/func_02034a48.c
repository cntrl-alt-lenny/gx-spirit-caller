extern int func_02033054(int (*a)(void), int (*b)(void), int c);
extern int func_02034a38(void);
extern int Task_InvokeLocked(void);

int func_02034a48(void) {
    int (*invoke)(int (*a)(void), int (*b)(void), int c) = func_02033054;
    return invoke(func_02034a38, Task_InvokeLocked, 0);
}
