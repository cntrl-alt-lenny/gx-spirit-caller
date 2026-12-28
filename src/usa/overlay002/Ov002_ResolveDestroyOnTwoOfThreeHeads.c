#include "../game/ov002_effect_steps.h"

extern char gOv002_DuelRequestAndReply[];
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);

/* Tosses three coins and destroys the target if the reply is 2 or more. */
int Ov002_ResolveDestroyOnTwoOfThreeHeads(Ov002Effect *effect) {
    int state;

    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto done;
    }
    state = EFFECTS.resolveResult;
    if (state == 0x7f) {
        goto tossed;
    }
    if (state != 0x80) {
        goto done;
    }
    Ov002_RequestCoinToss(effect->player, effect->slot, 3, 1);
    return 0x7f;
tossed:
    /* DUEL.replyValues[1] */
    if (*(u16 *)(gOv002_DuelRequestAndReply + 0xb2) >= 2) {
        Ov002_TryDestroyFirstTarget(effect);
    }
    return 0;
done:
    return 0;
}
