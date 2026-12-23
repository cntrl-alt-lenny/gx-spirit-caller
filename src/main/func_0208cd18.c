/* func_0208cd18: C-41 MMIO bit-clear + tail-call. */
extern int disableBankForX_(void *data);
extern char data_021a6312[];
int func_0208cd18(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return disableBankForX_(data_021a6312);
}
