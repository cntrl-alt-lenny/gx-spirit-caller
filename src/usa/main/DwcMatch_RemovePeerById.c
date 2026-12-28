typedef struct {
    char _pad0[0xf4];
    int ids[1]; /* +0xf4 */
} Ctx;

extern void *DwcMatch_GetWork(void);
extern int DwcMatch_RemovePeerAt(int index, int count);

int DwcMatch_RemovePeerById(int key, int count) {
    int i;
    if (DwcMatch_GetWork() == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (key == ((Ctx *)DwcMatch_GetWork())->ids[i]) {
            DwcMatch_RemovePeerAt(i, count);
            return 1;
        }
    }
    return 0;
}
