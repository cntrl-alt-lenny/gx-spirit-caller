#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern int resetBankForX_(void *arg);
extern char data_021a623a[];

int GX_ResetBankForSubBGExtPltt(void) {
    DISPCNT &= ~0x40000000;
    return resetBankForX_(data_021a623a);
}
