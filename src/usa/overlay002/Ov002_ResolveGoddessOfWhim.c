#include "../game/ov002_effect_steps.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

/* The player calls a coin toss. The second reply value of the toss is kept on this card. */
int Ov002_ResolveGoddessOfWhim(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(effect->player, effect->slot, 1, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 2, DUEL.replyValues[1]);
        return 0xa;
    }
    return 0;
}
