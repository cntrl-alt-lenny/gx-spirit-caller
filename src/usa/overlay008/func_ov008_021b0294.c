typedef struct {
    unsigned short first, selected, active;
    char pad[0xa2];
    unsigned short count;
} State;
extern State gOv008_OpeningPage;
extern unsigned int data_ov008_021b269c[][13];
extern void Ov008_GetTouchedScroll(int x, int *out, int a2);
extern int Ov008_GetBoughtPack(int thr);
extern int Ov008_GetBoughtCopy(int thr);
extern void Ov008_LoadScrolledPacksAndCards(int count, int direction);
extern void Ov008_LoadPacksAndCards(void);
void Ov008_ScrollOpeningPage(int x) {
    int pos = gOv008_OpeningPage.first;
    int old, delta;
    int bit, row, word;
    Ov008_GetTouchedScroll(x, &pos, gOv008_OpeningPage.count - 3);
    if (pos == gOv008_OpeningPage.first) return;
    old = gOv008_OpeningPage.first;
    gOv008_OpeningPage.first = pos;
    pos = old;
    delta = gOv008_OpeningPage.first - pos;
    if ((delta >= 0 ? delta : -delta) >= 5) {
        Ov008_LoadPacksAndCards();
    } else if (gOv008_OpeningPage.first > pos) {
        Ov008_LoadScrolledPacksAndCards(delta, 1);
    } else {
        Ov008_LoadScrolledPacksAndCards(pos - gOv008_OpeningPage.first, 0);
    }
    bit = Ov008_GetBoughtCopy(gOv008_OpeningPage.first + gOv008_OpeningPage.selected);
    row = Ov008_GetBoughtPack(gOv008_OpeningPage.first + gOv008_OpeningPage.selected);
    word = Ov008_GetBoughtCopy(gOv008_OpeningPage.first + gOv008_OpeningPage.selected);
    if ((data_ov008_021b269c[row][word / 32] & (1 << (bit % 32))) == 0)
        gOv008_OpeningPage.active = 0;
}

