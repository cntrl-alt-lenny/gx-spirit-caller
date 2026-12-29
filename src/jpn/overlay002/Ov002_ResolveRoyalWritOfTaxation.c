#include "../game/ov002_effect_steps.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_request.h"

/* Shows a random card of the other player's hand and records its id in a player effect. */
int Ov002_ResolveRoyalWritOfTaxation(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[(1 - effect->player) & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandIndexOrRemoval(1 - effect->player, 0);
        return 0x7f;
    case 0x7f: {
        u16 handIndex = DUEL.replyValues[0];
        Ov002CardWord *card = &DUEL.players[(1 - effect->player) & 1].hand[handIndex];
        int copy = card->index * 2 + card->player;
        int id = card->id;

        Ov002_QueueShowHandCard(1 - effect->player, copy);
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 0x11, (u16)id);
        return 0;
    }
    }
    return 0;
}
