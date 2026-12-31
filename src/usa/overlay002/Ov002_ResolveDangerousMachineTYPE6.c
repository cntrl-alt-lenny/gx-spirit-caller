#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_monster.h"

int Ov002_ResolveDangerousMachineTYPE6(Ov002Effect *self) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_RequestDieRoll(self->player, self->slot);
        return 0x7f;
    case 0x7f:
        switch (gOv002_Duel.replyValues[0]) {
        case 1:
            Ov002_RequestDiscard(self->player, 1, 0, 0);
            return 0;
        case 2:
            Ov002_RequestDiscard(1 - self->player, 1, 0, 1);
            return 0;
        case 3:
            Ov002_QueueEffectDraw(self->player, 1);
            return 0;
        case 4:
            Ov002_QueueEffectDraw(1 - self->player, 1);
            return 0;
        case 5:
            return Ov002_CountSlotsWhere(self, (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters)
                           ? 0x7e
                           : 0;
        case 6:
            Ov002_DestroySlot(self, self->player, self->slot);
            return 0;
        default:
            return 0;
        }
    case 0x7e:
        Ov002_ShowPrompt(self->player, MSG_DESTROY_OPPOSING_MONSTER);
        Ov002_StartSlotSelection(self->player, self->id,
                                 (int)Ov002_FitsSlotDestroyOpposingMonsters);
        return 0x7d;
    case 0x7d:
        if (!Ov002_IsTargetPicked()) {
            return 0x7e;
        }
        Ov002_DestroySlot(self, gOv002_Duel.selectedPlayer,
                          gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
        return 0;
    default:
        return 0;
    }
}
