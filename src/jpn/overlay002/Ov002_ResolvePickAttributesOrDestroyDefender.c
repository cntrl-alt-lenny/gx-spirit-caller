#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_ResolveDestroyBattleDefender(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_CountInGrave(int side, u32 id);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes);

int Ov002_ResolvePickAttributesOrDestroyDefender(Ov002Effect *self, Ov002Effect *previous) {
    if (self->event == EVENT_BEFORE_CALCULATION) {
        return Ov002_ResolveDestroyBattleDefender(self, previous);
    }
    switch (EFFECTS.resolveResult) {
    case 128: {
            int player = self->player;
            int slot = self->slot;
            int copy = self->copy;
            Ov002CardWord *key = &gOv002_Duel.players[player & 1].slots[slot].card;
            if (copy != COPY_AT(key)) {
                return 0;
            }
            if (gOv002_Duel.players[player & 1].slots[slot].faceUp == 0) {
                return 0;
            }
            self->targets[0] = Ov002_CountInGrave(player, self->id);
            if (self->targets[0] == 0) {
                return 0;
            }
            Ov002_RequestAttribute(self->player, self->id, self->targets[0], 255);
            return 127;
        }
    case 127:
        Ov002_QueueSetSlotCounter(self->player, self->slot, gOv002_Duel.replyValues[0]);
        EFFECTS.targetIndex = 1;
        return 126;
    case 126:
        for (; EFFECTS.targetIndex < 6; EFFECTS.targetIndex++) {
            int player = self->player;
            if (gOv002_Duel.players[player & 1].slots[self->slot].counter &
                    (1 << EFFECTS.targetIndex)) {
                Ov002_RequestCardPromptWithValue(1 - player, self->id, EFFECTS.targetIndex);
                EFFECTS.targetIndex++;
                return 126;
            }
        }
        return 0;
    }
    return 0;
}
