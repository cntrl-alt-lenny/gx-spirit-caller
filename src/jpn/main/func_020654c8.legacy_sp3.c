extern void *data_0219e888;
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(char *array, int index);
extern void GsNat_UpdateNegotiation(void *p);

void func_020654c8(void) {
    int i;

    if (data_0219e888 == 0) {
        return;
    }
    for (i = DArray_GetCount(data_0219e888) - 1; i >= 0; i--) {
        GsNat_UpdateNegotiation(DArray_GetItem(data_0219e888, i));
    }
}
