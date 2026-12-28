#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveSingleListedCopy(Ov002Effect *self, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return 0;
    }

    if (self->choiceCount != 1) {
        goto tail;
    }

    {
        int location = Ov002_FindCard(Ov002_GetTargetCopy(self, 0));
        int gravePlayer = location & 0xff;
        int area = ((u16)location >> 8) & 0xff;
        int graveIndex = (u16)((unsigned int)location >> 16);

        if (area != GRAVE) {
            goto tail;
        }

        if (Ov002_CanSpecialSummonFromGrave(self->player, gravePlayer, graveIndex) == 0) {
            goto tail;
        }

        {
            Ov002CardWord *card = &gOv002_Duel.players[gravePlayer & 1].grave[graveIndex];
            Ov002_StartSpecialSummonAskPosition(self->player, card, 1, self->id << 16);
        }
    }

tail:
    return 0;
}
