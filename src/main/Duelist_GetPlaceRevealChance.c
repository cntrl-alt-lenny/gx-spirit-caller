extern char *GetSystemWork(void);
extern int Duelist_GetDuelCount(int duelist);
extern int Spirit_GetEffect(int id);
extern signed char data_020b5b80[];

int Duelist_GetPlaceRevealChance(int i) {
    signed char *entry;
    signed char field3;

    (void) GetSystemWork();
    entry = data_020b5b80 + i * 7;
    field3 = entry[3];
    if (field3 == 0) {
        return 0;
    }
    if (field3 + Duelist_GetDuelCount(i) + Spirit_GetEffect(0xb) >= 100) {
        return 100;
    }
    return field3 + Duelist_GetDuelCount(i) + Spirit_GetEffect(0xb);
}
