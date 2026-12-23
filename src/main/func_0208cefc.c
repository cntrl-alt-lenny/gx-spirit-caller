/* func_0208cefc: C-41 MMIO bit-clear + tail-call. */
extern int resetBankForX_(void *data);
extern char data_021a6314[];
int func_0208cefc(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return resetBankForX_(data_021a6314);
}
