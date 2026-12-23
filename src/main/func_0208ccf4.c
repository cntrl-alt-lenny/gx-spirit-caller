/* func_0208ccf4: C-41 MMIO bit-clear + tail-call. */
extern int disableBankForX_(void *data);
extern char data_021a6314[];
int func_0208ccf4(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return disableBankForX_(data_021a6314);
}
