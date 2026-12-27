extern void *data_0219e888;
extern void DArray_FreeArray(void *);

void GsNat_FreeNegotiations(void) {
    if (data_0219e888 == 0) {
        return;
    }
    DArray_FreeArray(data_0219e888);
    data_0219e888 = 0;
}
