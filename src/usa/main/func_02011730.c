extern int func_02034734(void);
extern int func_020196a4(void);

/* EUR also returns 0 here when the word at 0xb88 of the main state is 3. */
int func_02011730(void) {
    if (func_02034734()) return 0;
    return func_020196a4();
}
