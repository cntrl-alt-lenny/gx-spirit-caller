typedef struct {
    char _0[0x8];
    int  key;
} entry_02065fa8_t;

struct DArray;
extern struct DArray *gGsNatNegotiations;
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(struct DArray *array, int index);

entry_02065fa8_t *GsNat_FindNegotiation(int key) {
    entry_02065fa8_t *e;
    int i;

    if (gGsNatNegotiations == 0) {
        return 0;
    }
    for (i = 0; i < DArray_GetCount(gGsNatNegotiations); i++) {
        e = DArray_GetItem(gGsNatNegotiations, i);
        if (e->key == key) {
            return e;
        }
    }
    return 0;
}
