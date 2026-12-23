/* func_0208cf20: C-41 MMIO bit-clear + tail-call. */
extern int resetBankForX_(void *data);
extern char data_021a6312[];
int func_0208cf20(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return resetBankForX_(data_021a6312);
}
