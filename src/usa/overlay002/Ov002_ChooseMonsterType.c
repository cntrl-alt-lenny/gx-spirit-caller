#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_AppendEffectChoice(void *self, unsigned short val);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_RequestMonsterType(int player, int effectId);

int Ov002_ChooseMonsterType(Ov002Effect *effect, int unusedPrevious) {
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_RequestMonsterType(effect->player, effect->id);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, DUEL.replyValues[0]);
        Ov002_AppendEffectChoice(effect, DUEL.replyValues[0]);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_RequestCardPromptWithValue(1 - effect->player, DNA_SURGERY, DUEL.replyValues[0]);
        EFFECTS.choiceState++;
        return 0;
    default:
        return 1;
    }
}
