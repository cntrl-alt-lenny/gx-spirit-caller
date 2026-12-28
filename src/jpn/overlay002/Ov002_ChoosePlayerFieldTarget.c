#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5b8]; int step; };
extern struct State gOv002_Chain;

extern void Ov002_ShowFieldTargetPrompt(Ov002Effect *self, Ov002Effect *arg1);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_ChoosePlayerFieldTarget(Ov002Effect *self, Ov002Effect *arg1) {
    switch (gOv002_Chain.step) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowFieldTargetPrompt(self, arg1);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsSlot);
        gOv002_Chain.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.step--;
        return 0;
    }
    return 1;
}
