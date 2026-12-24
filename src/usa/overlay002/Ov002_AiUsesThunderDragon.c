typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} S022961a0;

extern int Ov002_CountInDeck(int, int);

void Ov002_AiUsesThunderDragon(S022961a0 *p) {
    Ov002_CountInDeck(p->bit0, p->w0);
}
