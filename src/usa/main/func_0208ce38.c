extern int resetBankForX_(void *data);
extern char data_021a6232[];
int func_0208ce38(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return resetBankForX_(data_021a6232);
}
