/* func_02018d98: entry = GetSystemWork() + (Duelist_GetPerson(a0)-1)*24; return bit1
 * of entry->f16. Stride-24 family (cf. Duelist_GetDuelsToday). */
extern char *GetSystemWork(void);
extern int Duelist_GetPerson(int);
int func_02018d98(int a0){
    char *sys = GetSystemWork();
    int k = Duelist_GetPerson(a0);
    unsigned v = *(unsigned *)(sys + (k - 1) * 24 + 16);
    return (v << 30) >> 31;
}
