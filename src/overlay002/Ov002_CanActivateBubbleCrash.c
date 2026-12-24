extern char data_ov002_022cf16c[];
extern unsigned int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CanActivateBubbleCrash(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        unsigned int n = Ov002_CountFieldCardsIncludingBattle(i);
        unsigned int v = *(unsigned int *)(data_ov002_022cf16c + (i & 1) * 0x868 + 0xc);
        v += n;
        if (v >= 6) {
            return 1;
        }
    }
    return 0;
}
