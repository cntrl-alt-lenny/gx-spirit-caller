/* Ov002_CanActivateSoulDemolition (ov002): guarded probe of two Ov002_CanRemoveFromGrave
 * partner checks (SEQUENTIAL, not else-if -- confirmed against the raw
 * disassembly: the first attempt's failure to trigger Ov002_CountListableCards
 * falls through into the second attempt rather than skipping it), then a
 * final bits[12:13]==0 check. C-60 table family for the guard.
 */

typedef unsigned short u16;

struct S02204084 {
    u16 f0;
    u16 bit0 : 1;
    u16 b1_5 : 5;
    u16 b6_11 : 6;
    u16 b12_13 : 2;
    u16 b14_15 : 2;
};

extern char data_ov002_022cf16c[];
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(unsigned int player, u16 card, int filter);

int Ov002_CanActivateSoulDemolition(struct S02204084 *self) {
    if (Ov002_CountFaceUpMonstersOfType(self->bit0, 3) != 0 &&
        *(int *)(data_ov002_022cf16c + (self->bit0 & 1) * 0x868) > 0x1f4) {
        if (Ov002_CanRemoveFromGrave(self->bit0, 1 - self->bit0) != 0) {
            if (Ov002_CountListableCards(self->bit0, self->f0, 0) != 0) {
                return 2;
            }
        }
        if (Ov002_CanRemoveFromGrave(self->bit0, self->bit0) != 0) {
            if (Ov002_CountListableCards(1 - self->bit0, self->f0, 0) != 0) {
                return 2;
            }
        }
    }
    return self->b12_13 == 0;
}
