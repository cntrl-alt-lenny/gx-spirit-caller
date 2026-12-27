typedef struct {
    char pad[2];
    signed char field2;
    char pad2[4];
} Elem0201a0e0;

extern char *GetSystemWork(void);
extern int Duelist_GetDuelCount(int duelist);
extern Elem0201a0e0 data_020b5b80[];

int Spirit_GetObtainChance(int duelist) {
    int duels;
    Elem0201a0e0 *p;

    GetSystemWork();
    duels = Duelist_GetDuelCount(duelist);
    p = &data_020b5b80[duelist];
    return p->field2 + (duels >> 1);
}
