#include "../game/ov002_effect_steps.h"

#define SHOW_DECK EFFECTS.targetIndex

extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);

/* A short list requests a reveal. Only show the Deck if cards remain. */
int Ov002_ResolveDeSpellGermWeapon(Ov002Effect *effect) {
    int amount = effect->targets[2];
    int i;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        SHOW_DECK = Ov002_ListCards(1 - effect->player, effect->id, 0) < amount;
        Ov002_RequestCardListChoice(1 - effect->player, effect->id, amount);
        return 0x7f;
    case 0x7f:
        for (i = 0; i < DUEL.replyValues[0]; i++)
            Ov002_QueueRemoveFromPlayOrSendToGrave(1 - effect->player, DUEL.replyValues[i + 1], 1);
        return 0x7e;
    case 0x7e:
        if (SHOW_DECK != 0)
            Ov002_RequestShowOtherDeck(effect->player);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    default:
        return 0;
    }
}
