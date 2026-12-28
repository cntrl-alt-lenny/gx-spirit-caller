struct DArray;
extern struct DArray *gGsNatNegotiations;
extern void DArray_FreeArray(struct DArray *array);

void GsNat_FreeNegotiations(void) {
    if (gGsNatNegotiations == 0) {
        return;
    }
    DArray_FreeArray(gGsNatNegotiations);
    gGsNatNegotiations = 0;
}
