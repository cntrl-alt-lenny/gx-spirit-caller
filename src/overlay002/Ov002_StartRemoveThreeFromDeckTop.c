typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
    char pad2[8];
    unsigned short fieldc;
} S021f677c;

extern char gOv002_Duel_DeckCount[];
extern void Ov002_RemoveDeckTopFromPlay(int a, int b, int c);

int Ov002_StartRemoveThreeFromDeckTop(S021f677c *p) {
    int idx = p->bit0 & 1;
    if (*(unsigned int *)(gOv002_Duel_DeckCount + idx * 0x868) >= 3) {
        Ov002_RemoveDeckTopFromPlay(p->bit0, 3, 0);
        p->fieldc = 1;
    }
    return 1;
}
