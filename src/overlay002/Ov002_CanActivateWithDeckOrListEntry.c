typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
} S022065a0;

extern char data_ov002_022cf17c[];
extern int Ov002_GetCardListArgument(S022065a0 *self);
extern int Ov002_CountListableCards(int player, unsigned short card, int filter);

int Ov002_CanActivateWithDeckOrListEntry(S022065a0 *p, int unused1) {
    int player = p->bit0 & 1;
    if (*(int *)(data_ov002_022cf17c + player * 0x868) == 0) {
        int r = Ov002_GetCardListArgument(p);
        if (Ov002_CountListableCards(p->bit0, p->w0, r) == 0) {
            return 0;
        }
    }
    return 1;
}
