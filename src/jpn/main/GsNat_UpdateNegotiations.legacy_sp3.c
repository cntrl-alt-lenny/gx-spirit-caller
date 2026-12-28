struct DArray;
extern struct DArray *gGsNatNegotiations;
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(struct DArray *array, int index);
struct GsNatNegotiation;
extern void GsNat_UpdateNegotiation(struct GsNatNegotiation *negotiation);

void GsNat_UpdateNegotiations(void) {
    int i;

    if (gGsNatNegotiations == 0) {
        return;
    }
    for (i = DArray_GetCount(gGsNatNegotiations) - 1; i >= 0; i--) {
        GsNat_UpdateNegotiation(DArray_GetItem(gGsNatNegotiations, i));
    }
}
