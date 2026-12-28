#include "../game/ov002_effect_steps.h"

extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);

int Ov002_StartSelectAndSendSlot(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int slot = DUEL.selectedPlayer;
            int index = DUEL.selectedArea + DUEL.selectedIndex;
            effect->targets[1] = SLOT(slot, index).card.id;
            Ov002_SendSlotWithoutSourceId(effect, slot, index);
            return 1;
        }
        EFFECTS.startState--;
        return 0;
    default:
        return 1;
    }
}
