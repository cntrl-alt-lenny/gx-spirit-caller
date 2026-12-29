#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"

int Ov002_ChooseMonsterType(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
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
