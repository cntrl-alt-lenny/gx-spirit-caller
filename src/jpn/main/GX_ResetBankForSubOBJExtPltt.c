#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern int resetBankForX_(void *arg);
extern char data_021a623c[];

int GX_ResetBankForSubOBJExtPltt(void) {
    DISPCNT &= ~0x80000000;
    return resetBankForX_(data_021a623c);
}
