#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_AppendEffectChoice(Ov002Effect *self, unsigned short val);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern void Ov002_RequestAttribute(int player, int effectId, int low, int high);

int Ov002_ChooseAttribute(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (effect->copy != SLOT(effect->player, effect->slot).card.index * 2 + SLOT(effect->player,
                effect->slot).card.player) {
            return 1;
        }
        Ov002_RequestAttribute(effect->player, effect->id, 1, 0xff);
        EFFECTS.choiceState++;
        return 0;
    case 1: {
        u16 value = DUEL.replyValues[1];
        Ov002_QueueSetSlotCounter(effect->player, effect->slot, value);
        Ov002_AppendEffectChoice(effect, value);
        Ov002_RequestCardPromptWithValue(1 - effect->player, DNA_TRANSPLANT, value);
        EFFECTS.choiceState++;
        return 0;
    }
    }
    return 1;
}
