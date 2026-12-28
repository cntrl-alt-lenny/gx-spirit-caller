#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int phase; };

extern struct State gOv002_Chain;

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
/* The 0x7f path forwards r1 as in Ov002_ResolveSummonOrBranchByStoredType. */
extern int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_RequestSendHandToGrave(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_ResolveSendHandCardThenRevive(Ov002Effect *self, Ov002Effect *arg) {
    Ov002CardWord *card;
    u32 i;

    switch (gOv002_Chain.phase) {
    case 0x80:
        i = 0;
        if (i < gOv002_Duel.players[self->player & 1].handCount) {
            do {
                card = &gOv002_Duel.players[(u32)self->player & 1].hand[i];
                if (Ov002_SlotHasEffectValue(self->player, PLAYER_EFFECTS, 0x12a1, card->index * 2 +
                        card->player) == 0) {
                    Ov002_RequestSendHandToGrave(self->player, 1, 0, 0);
                    return 0x7f;
                }
                i++;
            } while (i < gOv002_Duel.players[self->player & 1].handCount);
        }
        return 0;
    case 0x7f:
        return Ov002_ResolveReviveGraveTarget(self, arg);
    default:
        return 0;
    }
}
