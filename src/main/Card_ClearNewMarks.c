extern int gCardTableLength;
extern unsigned char gSave[];

void Card_ClearNewMarks(void) {
    int i;
    int n = gCardTableLength;
    for (i = 0; i < n; i++) {
        gSave[0xf6c + i] &= ~8;
    }
}
