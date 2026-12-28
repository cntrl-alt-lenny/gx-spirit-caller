struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int Duelist_GetDuelCount(int duelist);
extern int Duelist_GetPlaceRevealChance(int);

int Duelist_CanRollPlaceReveal(int duelist) {
    GetSystemWork();
    if (Duelist_GetDuelCount(duelist) < 5) {
        goto ret0;
    }
    if (Duelist_GetPlaceRevealChance(duelist) > 0) {
        return 1;
    }
ret0:
    return 0;
}
