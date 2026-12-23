extern int disableBankForX_(void *data);
extern char data_021a6232[];
int func_0208cc30(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return disableBankForX_(data_021a6232);
}
