/* Set or clear the recipe reward bit. */
typedef struct {
    char _pad0[0x10];
    unsigned int f_10;
} record_18bc0_t;

extern void *GetSystemWork(void);
extern record_18bc0_t *Duelist_GetState(int duelist);

void Duelist_SetRecipeReceived(int duelist, unsigned int value) {
    record_18bc0_t *record;
    GetSystemWork();
    record = Duelist_GetState(duelist);
    record->f_10 = (record->f_10 & ~0x2) | (((value & 1) << 0x1f) >> 0x1e);
}
