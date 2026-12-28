#include "../game/ov002_summon.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp,
        int position, u32 sourceAndFlags);

int Ov002_ResolveRevivalJam(Ov002Effect *self, Ov002Effect *previous) {
    int graveIndex;
    if (self->event != EVENT_STANDBY) {
        unsigned char countdown = (DUEL.turnPlayer == self->player) + 1;
        Ov002_AddPlayerEffect(self->player, self->id, (u16)((countdown << 4) | 1), self->copy);
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, previous) == 0) {
        return 0;
    }
    graveIndex = Ov002_FindInGrave(self->player, self->copy);
    if (graveIndex >= 0) {
        if (Ov002_CanSpecialSummonFromGrave(self->player, self->player, graveIndex) != 0) {
            Ov002_StartSpecialSummon(self->player, &gOv002_Duel.players[self->player &
                    1].grave[graveIndex], 1, SUMMON_DEFENCE, self->id << 16);
        }
    }
    return 0;
}
