extern int disableBankForX_(void *data);
extern char data_021a6234[];
int func_0208cc0c(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return disableBankForX_(data_021a6234);
}
