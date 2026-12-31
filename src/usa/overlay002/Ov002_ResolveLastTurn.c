#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_slot_effects.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
                                     int kindAndParameter, unsigned short value);
int Ov002_ResolveLastTurn(Ov002Effect *self) {
    if (self->category == 0) {
        switch (EFFECTS.resolveResult) {
        case 0x80:
            if (gOv002_Duel.flags & 1) {
                return 0;
            }
            EFFECTS.targetIndex = 0x10;
            if (Ov002_CountFittingSlots(self) == 0) {
                return 0x7d;
            }
            Ov002_ShowPrompt(self->player, 0x7c);
            Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectStillFitsSlot);
            return 0x7f;
        case 0x7f:
            if (Ov002_IsTargetPicked() == 0) {
                return 0x80;
            }
            EFFECTS.targetIndex = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            return 0x7e;
        case 0x7e:
            if (EFFECTS.targetIndex <= 4) {
                Ov002_QueueAddSlotEffect(self->player, EFFECTS.targetIndex, self->id, 1, 0);
            }
            return 0x7d;
        case 0x7d: {
            int mask = -1;
            if (EFFECTS.targetIndex != 0x10) {
                mask &= ~(1 << (EFFECTS.targetIndex + (self->player << 4)));
            }
            Ov002_SendSlotsToGrave(self, mask);
            return 0x7c;
        }
        case 0x7c: {
            int i;
            for (i = 0; i < 2; i++) {
                int side = gOv002_Duel.turnPlayer ^ i;
                Ov002Player *row = &gOv002_Duel.players[side & 1];
                if (row->handCount != 0) {
                    Ov002_SendHandCardToGrave(side, &row->hand[0], 0);
                    return 0x7c;
                }
            }
            return 0x7b;
        }
        case 0x7b:
            Ov002_QueueAddPlayerEffect((1 - self->player), self->id, 1, 0);
            return 0;
        }
    }
    return 0;
}
