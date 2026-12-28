#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Shows a random card of the other player's hand and records its id in a player effect. */
int Ov002_ResolveRoyalWritOfTaxation(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[(1 - effect->player) & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandChoice(1 - effect->player, 0);
        return 0x7f;
    case 0x7f: {
        u16 handIndex = DUEL.replyValues[0];
        Ov002CardWord *card = &DUEL.players[(1 - effect->player) & 1].hand[handIndex];
        int copy = card->index * 2 + card->player;
        int id = card->id;

        Ov002_QueueShowHandCard(1 - effect->player, copy);
        Ov002_AddPlayerEffect(effect->player, effect->id, 0x11, (u16)id);
        return 0;
    }
    }
    return 0;
}
