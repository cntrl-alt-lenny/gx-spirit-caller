#include "../game/ov002_effect.h"
typedef unsigned short u16;
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateSendThreeKindsForSummon(Ov002Effect *self) {
    int old;
    if (Ov002_CanSlotGoToGrave(self->player, self->slot) == 0) return 0;
    old = self->unk7;
    self->unk7 = 0;
    if (Ov002_CountFittingSlots(self) == 0) return 0;
    self->unk7 = 1;
    if (Ov002_CountFittingSlots(self) == 0) return 0;
    self->unk7 = 2;
    if (Ov002_CountFittingSlots(self) == 0) return 0;
    self->unk7 = old;
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    if (*(int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868) == 0) {
        if (Ov002_CountListableCards(self->player, self->id, Ov002_GetCardListArgument(self)) == 0) return 0;
    }
    return 2;
}

