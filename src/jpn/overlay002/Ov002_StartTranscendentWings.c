#include "../game/ov002_effect_steps.h"

extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetHandSendCostCount(unsigned short *p);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartTranscendentWings(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_SendSlotWithoutSourceId(effect, DUEL.selectedPlayer,
                    DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.startState++;
            return 0;
        } else {
            EFFECTS.startState--;
            return 0;
        }
    case 2:
        Ov002_RequestSendHandAsCost(effect->player, Ov002_GetHandSendCostCount(&effect->id), 0, 0);
        return 1;
    default:
        return 1;
    }
}
