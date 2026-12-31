#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveAWingbeatOfGiantDragon(Ov002Effect *self, Ov002Effect *arg) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (!Ov002_CountFittingSlots(self)) {
            return 0;
        }
        Ov002_ShowPrompt(self->player, 0x6e);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked()) {
            if (Ov002_ReturnSlotToHand(self, gOv002_Duel.selectedPlayer,
                gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex)) {
                return 0x7e;
            }
            return 0;
        }
        return 0x80;
    case 0x7e:
        self->targets[1] = 1;
        Ov002_ResolveDestroyFittingSlots(self, arg);
        return 0;
    }
    return 0;
}
