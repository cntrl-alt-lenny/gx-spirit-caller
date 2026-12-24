/* Duelist_GetDuelsToday: stride-24 sibling of func_02018d98 — return bits 8-11 of
 * entry->f16. */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int);
int Duelist_GetDuelsToday(int a0){
    char *sys = GetSystemWork();
    int k = Duelist_GetPerson(a0);
    unsigned v = *(unsigned *)(sys + (k - 1) * 24 + 16);
    return (v << 20) >> 24;
}
