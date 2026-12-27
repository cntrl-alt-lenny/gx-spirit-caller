#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int phase; };

extern struct State data_ov002_022ce1a8;

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
/* The 0x7f path forwards r1 as in Ov002_ResolveSummonOrBranchByStoredType. */
extern int Ov002_ResolveReviveGraveTarget(void *effect, int arg);
extern void Ov002_RequestSendHandToGrave(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_ResolveSendHandCardThenRevive(struct Self *self, int arg) {
    Ov002CardWord *card;
    u32 i;

    switch (data_ov002_022ce1a8.phase) {
    case 0x80:
        i = 0;
        if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
            do {
                card = &data_ov002_022cf08c.players[(u32)self->side & 1].hand[i];
                if (Ov002_SlotHasEffectValue(self->side, PLAYER_EFFECTS, 0x12a1, card->index * 2 +
                        card->player) == 0) {
                    Ov002_RequestSendHandToGrave(self->side, 1, 0, 0);
                    return 0x7f;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
        }
        return 0;
    case 0x7f:
        return Ov002_ResolveReviveGraveTarget(self, arg);
    default:
        return 0;
    }
}
