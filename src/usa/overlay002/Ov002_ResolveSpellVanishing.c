#include "../game/ov002_chain.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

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
        Ov002_SendDeckCardsToGraveOrRemoveByName(1 - effect->player, previous->id, 1, 1);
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
