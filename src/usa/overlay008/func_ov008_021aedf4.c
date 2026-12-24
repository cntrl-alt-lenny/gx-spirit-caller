extern int Script_GetSharedValue(int idx);
extern int Script_SetSharedValue(unsigned int idx, unsigned int v);
extern int Script_Close(void *);
extern int Ov008_GetBoughtPack(int thr);
extern int Ov008_GetBoughtCopy(int thr);
extern char gOv008_Info[];
typedef struct { unsigned short a, b, flag; unsigned char pad[0xa4]; unsigned short tail; } State;
extern State gOv008_OpeningPage;
extern char data_ov008_021b269c[];
void Ov008_EndOpeningScript(void) {
    int row, index, bit; int *word; int value;
    Script_SetSharedValue(0, Script_GetSharedValue(0) & ~2);
    Script_Close(*(void **)(gOv008_Info + 8));
    row = Ov008_GetBoughtPack(gOv008_OpeningPage.a + gOv008_OpeningPage.b);
    index = Ov008_GetBoughtCopy(gOv008_OpeningPage.a + gOv008_OpeningPage.b);

    ((int *)(data_ov008_021b269c + row * 52))[index / 32] |= 1 << (Ov008_GetBoughtCopy(gOv008_OpeningPage.a + gOv008_OpeningPage.b) % 32);
    gOv008_OpeningPage.flag = 1;
    gOv008_OpeningPage.tail = 0;
}







