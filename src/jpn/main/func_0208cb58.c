#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern int disableBankForX_(void *arg);
extern char data_021a623a[];

int func_0208cb58(void) {
    DISPCNT &= ~0x40000000;
    return disableBankForX_(data_021a623a);
}
