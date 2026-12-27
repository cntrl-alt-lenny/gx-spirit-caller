typedef struct {
    signed char field0;
    signed char field1;
    signed char field2;
    signed char field3;
    signed char field4;
    signed char field5;
    signed char field6;
} CharParam;

extern const CharParam data_020b5a8c[];
extern void *GetSystemWork(void);
extern int Duelist_GetDuelCount(int duelist);
extern int Spirit_GetEffect(int id);

int Duelist_GetRecipeRewardChance(int id) {
    const CharParam *p = &data_020b5a8c[id];
    int duels;

    GetSystemWork();
    duels = Duelist_GetDuelCount(id);
    return p->field4 + duels * 2 + Spirit_GetEffect(8);
}
