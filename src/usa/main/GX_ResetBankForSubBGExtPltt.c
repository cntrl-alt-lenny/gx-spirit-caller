#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned short resetBankForX_(void *arg);
extern char gGxVramSubBgExtPlttBank[];

int GX_ResetBankForSubBGExtPltt(void) {
    DISPCNT &= ~0x40000000;
    return resetBankForX_(gGxVramSubBgExtPlttBank);
}
