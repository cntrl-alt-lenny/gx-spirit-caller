typedef unsigned short u16;
struct Card {
    u16 id;
    u16 player:1;
    u16 row:5;
    u16 rest:10;
    u16 f4;
    u16 low:8;
    u16 high:8;
};
extern int func_ov002_021c23ac(unsigned int player, unsigned int index);
extern int Ov002_CountFittingSlots(void *effect);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetCardListArgument(void *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern char data_ov002_022cf17c[];
int Ov002_CanActivateSendThreeKindsForSummon(struct Card *self) {
    int old;
    if (func_ov002_021c23ac(self->player, self->row) == 0) return 0;
    old = self->high;
    self->high = 0;
    if (Ov002_CountFittingSlots(self) == 0) return 0;
    self->high = 1;
    if (Ov002_CountFittingSlots(self) == 0) return 0;
    self->high = 2;
    if (Ov002_CountFittingSlots(self) == 0) return 0;
    self->high = old;
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    if (*(int *)(data_ov002_022cf17c + (self->player & 1) * 0x868) == 0) {
        if (Ov002_CountListableCards(self->player, self->id, Ov002_GetCardListArgument(self)) == 0) return 0;
    }
    return 2;
}

