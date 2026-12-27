#include "game/ov002_areas.h"

struct Self {
    unsigned short id;
    unsigned short player : 1;
    unsigned short slot : 5;
    unsigned short rest : 8;
    unsigned short flip : 1;
    unsigned short last : 1;
};
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int Ov002_IsZoneUsable(int side, int slot);
extern int Ov002_GetCardListArgument(struct Self *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int data_ov002_022cf17c[];

int Ov002_CanActivateTributeSelfToSpecialSummon(struct Self *self, int unused1) {
    int other = self->player ^ self->flip;
    if (Ov002_CanSpecialSummon(other) == 0) return 0;
    if (*(int *)((char *)data_ov002_022cf17c + (self->player & 1) * 0x868) == 0) {
        int value = Ov002_GetCardListArgument(self);
        if (Ov002_CountListableCards(self->player, self->id, value) == 0) return 0;
    }
    if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, 0xfa7) != 0) return 0;
    if (Ov002_CanTribute(other, self->player, self->slot) == 0) return 0;
    if (Ov002_CountFreeMonsterZonesFor((int)self, other) != 0 ||
        (other == self->player && Ov002_IsZoneUsable(self->player, self->slot) != 0)) return 1;
    return 0;
}


