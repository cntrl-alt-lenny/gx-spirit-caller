#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
extern int gOv002_PlayerTypes[];

extern void Ov002_ShowFieldTargetPrompt(Ov002Effect *self, Ov002Effect *unused1);
extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy);

int Ov002_ChooseDarkSpiritOfTheSilent(Ov002Effect *self, Ov002Effect *previous) {
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_AddTarget(self, BATTLE.player, BATTLE.slot);
        if (gOv002_PlayerTypes[self->player] == 1) {
            return Ov002_AiChooseEffectTarget(self, previous, self->id);
        }
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowFieldTargetPrompt(self, previous);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        } else {
            EFFECTS.choiceState--;
            return 0;
        }
    default: return 1;
    }
}
