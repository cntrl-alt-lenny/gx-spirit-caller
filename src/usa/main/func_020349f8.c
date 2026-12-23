extern int func_02033000(int (*a)(void), int (*b)(void), int c);
extern int func_020349e8(void);
extern int Task_InvokeLocked(void);

int func_020349f8(void) {
    int (*invoke)(int (*a)(void), int (*b)(void), int c) = func_02033000;
    return invoke(func_020349e8, Task_InvokeLocked, 0);
}
