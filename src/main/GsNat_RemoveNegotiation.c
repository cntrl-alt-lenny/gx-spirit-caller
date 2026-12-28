/* GsNat_RemoveNegotiation: linear search; for i in [0,count) compare key against
 * DArray_GetItem(g,i); on match tail-call DArray_RemoveSlot(g,i). count via
 * DArray_GetCount(g); guard count<=0.
 *
 *   n=DArray_GetCount(*g); if(n<=0) return;
 *   for(i=0;;){ if(key==DArray_GetItem(*g,i)) { DArray_RemoveSlot(*g,i); return; }
 *              if(++i>=DArray_GetCount(*g)) return; }
 */

struct DArray;
extern struct DArray *gGsNatNegotiations;
extern void  DArray_RemoveSlot(struct DArray *array, int index);
extern void *DArray_GetItem(struct DArray *array, int index);
extern int   DArray_GetCount(void *array);

void GsNat_RemoveNegotiation(void *key) {
    int i = 0;

    if (DArray_GetCount(gGsNatNegotiations) <= 0) return;
    do {
        if (key == DArray_GetItem(gGsNatNegotiations, i)) {
            DArray_RemoveSlot(gGsNatNegotiations, i);
            return;
        }
        i++;
    } while (i < DArray_GetCount(gGsNatNegotiations));
}
