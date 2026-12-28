#include "../game/ov002_chain.h"

extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);
extern int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unused1);
int Ov002_ResolveAWingbeatOfGiantDragon(Ov002Effect *self, Ov002Effect *arg) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (!Ov002_CountFittingSlots(self)) return 0;
        Ov002_ShowPrompt(self->player, 0x6e);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked()) {
            if (Ov002_ReturnSlotToHand(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex)) return 0x7e;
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
