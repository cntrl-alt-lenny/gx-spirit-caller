#include "../game/ov002_effect_steps.h"

extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);

/* The first target names a player. If it names the effect's own player, they discard a card of
 * their choice. Otherwise the effect's player picks one from the other hand to be discarded. */
int Ov002_ResolveDiscardChosenOpponentCard(Ov002Effect *effect) {
    int target = effect->targets[0] & 1;
    int state;

    if (effect->effectNegated) {
        return 0;
    }
    state = EFFECTS.resolveResult;
    if (state != 0x7f) {
        if (state == RESOLVE_BEGIN) {
            if (target == effect->player) {
                Ov002_RequestDiscard(target, 1, 0, 0);
                return 0;
            }
            if (DUEL.players[(1 - effect->player) & 1].handCount == 0) {
                return 0;
            }
            Ov002_RequestChooseOtherHandCard(effect->player, effect->id, 1);
            return 0x7f;
        }
    } else {
        Ov002_DiscardHandCard(1 - effect->player, DUEL.replyValues[0], 1);
        return 0;
    }
    return 0;
}
