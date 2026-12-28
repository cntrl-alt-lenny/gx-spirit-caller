#include "../game/ov002_chain.h"

extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int player, int id, int all, int flag);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ResolveNegateAndDestroyEffect(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveSpellVanishing(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_ResolveNegateAndDestroyEffect(effect, previous);
        return 0x7f;
    case 0x7f:
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        return 0x7e;
    case 0x7e: {
        int player = 1 - effect->player;
        unsigned i;
        unsigned id;
        unsigned count = DUEL.players[player & 1].handCount;
        i = 0;
        if (i < count) {
            id = previous->id;
            do {
                if (DUEL.players[player & 1].hand[i].id == id) {
                    Ov002_SendHandCardToGrave(player, &DUEL.players[player & 1].hand[i], 1);
                    return 0x7e;
                }
                i++;
            } while (i < count);
        }
        return 0x7d;
    }
    case 0x7d:
        Ov002_SendDeckCardsToGraveOrRemoveById(1 - effect->player, previous->id, 1, 1);
        return 0x7c;
    case 0x7c:
        Ov002_RequestShowOtherDeck(effect->player);
        return 0x7b;
    case 0x7b:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0x7a;
    case 0x7a:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
