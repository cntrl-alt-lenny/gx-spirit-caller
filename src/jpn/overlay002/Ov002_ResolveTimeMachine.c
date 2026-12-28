#include "../game/ov002_chain.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp,
        int position, u32 sourceAndFlags);

int Ov002_ResolveTimeMachine(Ov002Effect *self) {
    int packed;
    int player, area, graveIndex;
    if (self->effectNegated) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(self->player) != 0) {
        if (Ov002_CanSpecialSummon(self->player) != 0) {
            packed = Ov002_FindCard(self->eventCopy);
            player = (u8)packed;
            area = (u8)((u16)packed >> 8);
            graveIndex = (u16)((u32)packed >> 16);
            if (area == GRAVE) {
                if (Ov002_CanSpecialSummonFromGrave(self->player, player, graveIndex) != 0) {
                    Ov002CardWord *record = Ov002_GetCardWord(player, area, graveIndex);
                    Ov002_StartSpecialSummon(self->eventPlayer, record, 1,
                            self->departure.battlePosition, 0);
                }
            }
        }
    }
    return 0;
}
