extern int resetBankForX_(void *data);
extern char data_021a6234[];
int func_0208ce14(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return resetBankForX_(data_021a6234);
}
