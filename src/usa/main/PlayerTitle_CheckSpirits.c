extern char gPlayerTitleRequiredSpirits[];
extern int PlayerTitle_IsUnlocked(int title);
extern void PlayerTitle_Unlock(int title);
extern int Duelist_GetRecord(int duelist, int result);

void PlayerTitle_CheckSpirits(int unused0) {
    unsigned char duelists[13];
    int unlocked;

    unlocked = PlayerTitle_IsUnlocked(0xb);
    if (unlocked != 0) {
        return;
    }
    {
        unsigned int n = 6;
        unsigned char *dst = duelists;
        unsigned char *src = (unsigned char *)gPlayerTitleRequiredSpirits;

        do {
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } while (--n != 0);
        dst[0] = src[0];
    }
    {
        unsigned int j;
        int duelist;
        int result = 0;
        unsigned char *p = duelists;

        for (j = 0; j < 13; j++, p++) {
            duelist = *p;
            int a = Duelist_GetRecord(duelist, 2);
            int b = Duelist_GetRecord(duelist, result);
            int c = Duelist_GetRecord(duelist, 1);
            int sum = a + (b + c);

            if (sum == 0) {
                return;
            }
        }
    }
    PlayerTitle_Unlock(0xb);
}
