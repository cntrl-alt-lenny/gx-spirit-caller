extern void *data_0219e968;
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(char *array, int index);
extern void GsNat_UpdateNegotiation(void *p);

void func_0206553c(void) {
    int i;

    if (data_0219e968 == 0) {
        return;
    }
    for (i = DArray_GetCount(data_0219e968) - 1; i >= 0; i--) {
        GsNat_UpdateNegotiation(DArray_GetItem(data_0219e968, i));
    }
}
