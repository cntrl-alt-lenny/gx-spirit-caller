struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int Duelist_GetRecord(int duelist, int result);
extern void Mail_SendAfterThirtyDuels(int duelist);

void Mail_CheckThirtyDuels(int duelist) {
    int result2, result0, result1;

    GetSystemWork();
    result2 = Duelist_GetRecord(duelist, 2);
    result0 = Duelist_GetRecord(duelist, 0);
    result1 = Duelist_GetRecord(duelist, 1);
    if (result2 + (result0 + result1) == 30) {
        Mail_SendAfterThirtyDuels(duelist);
    }
}
