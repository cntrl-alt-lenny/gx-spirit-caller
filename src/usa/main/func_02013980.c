/* func_02013980: which of the three groups of func_02013948 the current value of func_020190f0 is in. */
extern unsigned int func_020190f0(void);
extern int func_02013948(int x);

int func_02013980(void) {
    return func_02013948(func_020190f0());
}
