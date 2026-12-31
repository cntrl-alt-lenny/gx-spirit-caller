#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_slot_effects.h"

/* An Ov002Effect: masks and count are its first three targets. */

int Ov002_ResolveDestroyAgainByGraveIncrease(Ov002Effect *self) {
    char buf[256];
    switch (EFFECTS.resolveResult) {
    case 0x80:
        EFFECTS.targetIndex = gOv002_Duel.players[0].graveCount + gOv002_Duel.players[1].graveCount;
        Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
        Ov002_QueueAddPlayerEffect(self->player, self->id, 1, 0);
        return 0x7f;
    case 0x7f:
        {
            int a = gOv002_Duel.players[0].graveCount;
            int b = gOv002_Duel.players[1].graveCount;
            EFFECTS.targetIndex = (a + b) - EFFECTS.targetIndex;
        }
        self->targets[0] = self->targets[1] = 0;
        self->targets[2] = 1;
        if (EFFECTS.targetIndex <= 0) {
            return 0;
        }
        if (Ov002_CountFittingSlots(self) == 0) {
            return 0;
        }
        Ov002_FormatDialogNumber(buf, (const char *)MSG_DESTROY_CARD, EFFECTS.targetIndex);
        Ov002_ShowPrompt(self->player, (int)buf);
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) {
            return 0x7c;
        }
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked()) {
            int player = gOv002_Duel.selectedPlayer;
            int shift = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            self->targets[player] |= 1 << shift;
            Ov002_QueueShowTargetSlot(player, shift);
            if (--EFFECTS.targetIndex) {
                return 0x7e;
            }
            return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        Ov002_DestroySlots(self, self->targets[0] | (self->targets[1] << 16));
        return 0;
    }
    return 0;
}
