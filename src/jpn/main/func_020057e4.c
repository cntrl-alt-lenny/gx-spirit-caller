/* func_020057e4: with the VBlank interrupt off, set the callback kept
 * at data_02103fcc+0x4 (0 for none). */

extern unsigned int func_02090574(unsigned int value);
extern char data_02103fcc[];

void func_020057e4(void (*callback)(void)) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    func_02090574(*reg_ie & ~1u);
    *(void (**)(void))(data_02103fcc + 0x4) = callback;
    func_02090574(*reg_ie | 1u);
}
