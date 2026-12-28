#include "../game/ov002_effect_steps.h"

extern int Ov002_TributeOwnSlots(int player, int mask);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsTargetPicked(void);

/* The player picks a monster, which is tributed together with this card. */
int Ov002_StartHandOfNephthys(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartKind10SlotSelection(effect->player, 1, Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;
            int target = slot + (player << 4);
            int source = effect->slot + (effect->player << 4);
            unsigned mask = 1u << target;

            mask |= 1u << source;
            Ov002_TributeOwnSlots(effect->player, mask);
            EFFECTS.startState++;
            return 0;
        }
        EFFECTS.startState--;
        return 0;
    default:
        return 1;
    }
}
