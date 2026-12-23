/* NNS_FndFreeToExpHeap: build a temp record from p - 0x10, add it to the lists at
 * o + 0x24 (RemoveMBlock on the second list, RecycleRegion on the first). */
typedef struct {
    int w[3];
} Tmp;
extern void GetRegionOfMBlock(Tmp *t, int a);
extern void RemoveMBlock(void *list, int a);
extern void RecycleRegion(void *list, Tmp *t);

void NNS_FndFreeToExpHeap(char *o, int p) {
    Tmp t;
    char *q = o + 0x24;
    int a = p - 0x10;

    GetRegionOfMBlock(&t, a);
    RemoveMBlock(q + 8, a);
    RecycleRegion(q, &t);
}
