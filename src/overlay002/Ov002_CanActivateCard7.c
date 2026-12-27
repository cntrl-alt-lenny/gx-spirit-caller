/* Ov002_CanActivateCard7: self's +2 halfword carries bit0 + a 5-bit field
 * (same F2Bits shape as Ov002_CanActivateTreasureMap/Ov002_ResolveTheDragonsBead); forward to a
 * sink, and if >=2, gate on a d016c flag before firing a second sink. */
struct Ov002Self { unsigned short f0; unsigned short b0 : 1; };
struct F2Bits { unsigned short b0 : 1; unsigned short f1_5 : 5; };

extern int Ov002_CountFaceUpCardsOfExcept(int player, int want, int exclude);
extern char data_ov002_022d016c[];
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int Ov002_CanActivateCard7(struct Ov002Self *self) {
    struct F2Bits *f2 = (struct F2Bits *)((char *)self + 2);
    if (Ov002_CountFaceUpCardsOfExcept(f2->b0, self->f0, f2->f1_5) >= 2) {
        if (*(int *)(data_ov002_022d016c + 0xcf8) != 0) {
            if (Ov002_CountActiveCardsOf(1 - f2->b0, 0x178b, -1) != 0)
                return 0;
        }
    }
    return 2;
}
