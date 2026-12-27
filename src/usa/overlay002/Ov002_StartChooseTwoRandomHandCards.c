typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
    char pad2[8];
    unsigned short fieldc;
} S021f67d0;

extern int Ov002_CountHandExceptSource(S021f67d0 *, int);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);

int Ov002_StartChooseTwoRandomHandCards(S021f67d0 *p) {
    if (Ov002_CountHandExceptSource(p, p->bit0) >= 2) {
        Ov002_RequestRandomHandChoice(p->bit0, 2);
        p->fieldc = 1;
    }
    return 1;
}
