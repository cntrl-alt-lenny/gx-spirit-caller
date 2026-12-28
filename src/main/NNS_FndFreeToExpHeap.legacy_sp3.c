/* NNS_FndFreeToExpHeap: build a temp record from p - 0x10, add it to the lists at
 * o + 0x24 (RemoveMBlock on the second list, RecycleRegion on the first). */
typedef struct {
    int w[3];
} Tmp;
extern void GetRegionOfMBlock(Tmp *out, int a);
struct FndMBlock;
struct FndMBlockList;
extern struct FndMBlock *RemoveMBlock(struct FndMBlockList *list, struct FndMBlock *block);
extern int RecycleRegion(void *list, Tmp *t);

void NNS_FndFreeToExpHeap(char *o, int p) {
    Tmp t;
    char *q = o + 0x24;
    int a = p - 0x10;

    GetRegionOfMBlock(&t, a);
    RemoveMBlock((struct FndMBlockList *)(q + 8), (struct FndMBlock *)a);
    RecycleRegion(q, &t);
}
