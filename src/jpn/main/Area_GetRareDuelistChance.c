typedef struct {
    char _pad0[0x8e4];
    unsigned int f_8e4;
} sys_work_t;

extern sys_work_t *GetSystemWork(void);
extern int Spirit_GetEffect(int id);

unsigned int Area_GetRareDuelistChance(void) {
    sys_work_t *sw = GetSystemWork();
    int x = Spirit_GetEffect(6);
    return ((sw->f_8e4 >> 25) * x) >> 12;
}
