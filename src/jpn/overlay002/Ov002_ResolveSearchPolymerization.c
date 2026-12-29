#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveSearchPolymerization(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80: {
        int idx = Ov002_FindInDeckByName(effect->player, POLYMERIZATION);
        if (idx >= 0) {
            if (Ov002_AddDeckCardToHand(effect->player, ((char *)&DUEL) + (effect->player & 1) *
                    0x868 + 0x260 + idx * 4)) {
                return 0x64;
            }
        }
        Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
        return 0x6f;
    }
    case 0x6f:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
